"""Package compatibility regressions, using locally generated, small fixtures."""
import json
import struct
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

TOOLS = Path(__file__).resolve().parents[1] / "tools"
sys.path.insert(0, str(TOOLS))
from xbox_package import APPX, assess, snapshot


class PackageCompatibility(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        self.manifests("1.0.0.1")
        pe = bytearray(256)
        pe[:2] = b"MZ"
        struct.pack_into("<I", pe, 60, 128)
        pe[128:134] = b"PE\0\0\x64\x86"
        pe[152:154] = b"\x0b\x02"
        (self.root / "example.exe").write_bytes(pe)
        (self.root / "script.rpf").write_bytes(b"example script resource")
        self.story = self.root / "pack" / "test" / "test_script.rpf"
        self.story.parent.mkdir(parents=True)
        self.story.write_bytes(b"test archive")
        self.v1 = {"id": "fixture-a", **snapshot(self.root)}

    def manifests(self, version, app_version=None, name="example.exe"):
        identity = '<Identity Name="Example" Publisher="Local" Version="{}"/>'
        game = (f'<Game>{identity.format(version)}<TitleId>00000001</TitleId><ExecutableList>'
                f'<Executable Name="{name}" TargetDeviceFamily="Scarlett" Id="Test"/></ExecutableList></Game>')
        (self.root / "MicrosoftGame.Config").write_text(game, encoding="utf-8")
        appx = (f'<Package xmlns="{APPX[1:-1]}">{identity.format(app_version or version)}<Applications>'
                f'<Application Executable="{name}" Id="Test"/></Applications></Package>')
        (self.root / "appxmanifest.xml").write_text(appx, encoding="utf-8")

    def report(self, *extra):
        return assess(snapshot(self.root), [self.v1, *extra])

    def test_known_build_then_reviewed_update(self):
        self.assertEqual(self.report()["profile"], "fixture-a")
        self.manifests("1.0.0.2")
        unknown = self.report()
        self.assertEqual(unknown["status"], "unknown")
        self.assertIsNone(unknown["profile"])
        self.assertIn("version", unknown["differences"]["fixture-a"]["identity"])
        candidate = {"id": "fixture-b", **snapshot(self.root)}
        self.assertEqual(self.report(candidate)["profile"], "fixture-b")
        self.manifests("1.0.0.1")
        self.assertEqual(self.report(candidate)["profile"], "fixture-a")

    def test_changed_bytes_with_same_size(self):
        self.story.write_bytes(b"Test archive")
        r = self.report()
        self.assertEqual(r["status"], "changed")
        self.assertIsNone(r["profile"])
        self.assertEqual(list(r["differences"]["fixture-a"]), ["pack/test/test_script.rpf"])

    def test_missing_base_and_extra_pack(self):
        (self.root / "script.rpf").unlink()
        self.story.with_name("new_script.rpf").write_bytes(b"new")
        diff = self.report()["differences"]["fixture-a"]
        self.assertIsNone(diff["script.rpf"]["actual"])
        self.assertIsNone(diff["pack/test/new_script.rpf"]["expected"])

    def test_changed_executable_same_version(self):
        with (self.root / "example.exe").open("ab") as f:
            f.write(b"new code")
        self.assertIn("example.exe", self.report()["differences"]["fixture-a"])

    def test_conflicting_manifests(self):
        self.manifests("1.0.0.1", "1.0.5.0")
        with self.assertRaisesRegex(ValueError, "Version differs"):
            self.report()

    def test_disallowed_executable_path(self):
        self.manifests("1.0.0.1", name="../other.exe")
        with self.assertRaisesRegex(ValueError, "file name"):
            self.report()

    def test_invalid_pe(self):
        (self.root / "example.exe").write_bytes(b"wrong image")
        with self.assertRaisesRegex(ValueError, "DOS header"):
            self.report()

    def test_ambiguous_profiles(self):
        with self.assertRaisesRegex(ValueError, "ambiguous"):
            self.report(dict(self.v1, id="fixture-duplicate"))

    def test_unrecognized_package_stops_before_loading_plugin(self):
        process = subprocess.run([sys.executable, str(TOOLS / "shvi.py"), "run-sample", str(self.root),
                                  "--bin-dir", "missing-library-directory"], capture_output=True, text=True)
        self.assertEqual(process.returncode, 2, process.stdout + process.stderr)
        self.assertEqual(json.loads(process.stdout)["status"], "unknown")
