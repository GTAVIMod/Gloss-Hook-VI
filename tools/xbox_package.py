"""Read Xbox package identity and compare offline script-related build fingerprints."""
import hashlib
import json
import re
import struct
from pathlib import Path, PureWindowsPath
from xml.etree import ElementTree as ET


APPX = "{http://schemas.microsoft.com/appx/manifest/foundation/windows10}"
CATALOG = Path(__file__).resolve().parents[1] / "profiles" / "xbox-scarlett.json"
GAME_CONFIG = "MicrosoftGame.Config"
APP_MANIFEST = "appxmanifest.xml"


def one(parent, path):
    nodes = parent.findall(path)
    if len(nodes) != 1:
        raise ValueError(f"expected exactly one {path} in {parent.tag}, got {len(nodes)}")
    return nodes[0]


def attribute(node, name):
    value = node.get(name)
    if not value:
        raise ValueError(f"missing {name} on {node.tag}")
    return value


def member(root, name):
    candidate = (root / name).resolve()
    if not candidate.is_relative_to(root):
        raise ValueError(f"package member outside root: {name}")
    return candidate


def read_manifest(root, name):
    with member(root, name).open("rb") as stream:
        data = stream.read(1024 * 1024 + 1)
    if len(data) > 1024 * 1024:
        raise ValueError(f"manifest too large: {name}")
    return ET.fromstring(data), {"bytes": len(data), "sha256": hashlib.sha256(data).hexdigest()}


def package_identity(game, appx):
    if game.tag != "Game" or appx.tag != APPX + "Package":
        raise ValueError("unrecognized package manifest format")
    game_id = one(game, "Identity")
    appx_id = one(appx, APPX + "Identity")
    identity = {}
    for key in ("Name", "Publisher", "Version"):
        value = attribute(game_id, key)
        if value != attribute(appx_id, key):
            raise ValueError(f"{key} differs between {GAME_CONFIG} and {APP_MANIFEST}")
        identity[key.lower()] = value
    version = identity["version"]
    if not re.fullmatch(r"[0-9]{1,5}(\.[0-9]{1,5}){3}", version) or max(map(int, version.split("."))) > 65535:
        raise ValueError(f"invalid package version: {version}")
    exe = one(game, "ExecutableList/Executable")
    app = one(appx, APPX + "Applications/" + APPX + "Application")
    name = attribute(exe, "Name")
    app_id = attribute(exe, "Id")
    if (name, app_id) != (attribute(app, "Executable"), attribute(app, "Id")):
        raise ValueError("manifest executable or application ID mismatch")
    if not re.fullmatch(r"[A-Za-z0-9_.-]+\.exe", name, re.IGNORECASE) or PureWindowsPath(name).is_reserved():
        raise ValueError(f"unsupported executable file name: {name}")
    title = (one(game, "TitleId").text or "").strip()
    if not re.fullmatch(r"[0-9A-Fa-f]{8}", title):
        raise ValueError("invalid Xbox TitleId")
    identity.update(title_id=title.upper(), device_family=attribute(exe, "TargetDeviceFamily"),
                    application_id=app_id, executable=name)
    return identity


def verify_pe(stream):
    header = stream.read(64)
    if len(header) != 64 or header[:2] != b"MZ":
        raise ValueError("missing DOS header in declared executable")
    stream.seek(struct.unpack_from("<I", header, 60)[0])
    nt = stream.read(26)
    if len(nt) != 26 or nt[:6] != b"PE\0\0\x64\x86" or nt[24:26] != b"\x0b\x02":
        raise ValueError("declared executable is not an AMD64 PE32+ image")
    stream.seek(0)


def measure(path, *, executable=False):
    sha = hashlib.sha256()
    size = 0
    with path.open("rb") as stream:
        if executable:
            verify_pe(stream)
        while block := stream.read(1024 * 1024):
            sha.update(block)
            size += len(block)
    return {"bytes": size, "sha256": sha.hexdigest()}


def snapshot(directory):
    root = Path(directory).resolve(strict=True)
    game, game_hash = read_manifest(root, GAME_CONFIG)
    appx, appx_hash = read_manifest(root, APP_MANIFEST)
    identity = package_identity(game, appx)
    files = {GAME_CONFIG: game_hash, APP_MANIFEST: appx_hash}
    exe = identity["executable"]
    members = {exe, "script.rpf"}
    pack = member(root, "pack")
    if pack.is_dir():
        for folder in sorted(pack.iterdir()):
            if folder.is_dir():
                member(root, folder.relative_to(root))
                members.update(p.relative_to(root).as_posix() for p in folder.glob("*_script.rpf"))
    for name in sorted(members):
        path = member(root, name)
        if path.is_file():
            files[name] = measure(path, executable=name == exe)
    return {"identity": identity, "files": files}


def changes(before, after):
    return {key: {"expected": before.get(key), "actual": after.get(key)}
            for key in sorted(before.keys() | after.keys()) if before.get(key) != after.get(key)}


def assess(observed, profiles):
    identity, files = observed["identity"], observed["files"]
    matches = [p for p in profiles if p["identity"] == identity]
    required = {GAME_CONFIG, APP_MANIFEST, identity["executable"], "script.rpf"}
    exact = [p for p in matches if required <= files.keys() and p["files"] == files]
    if len(exact) > 1:
        raise ValueError("ambiguous build fingerprint in profile catalog")
    result = {"status": "unknown", "profile": None, "mode": "offline-package",
              "in_game_validated": False, **observed}
    if exact:
        result.update(status="recognized", profile=exact[0]["id"])
    elif matches:
        result.update(status="changed", differences={p["id"]: changes(p["files"], files) for p in matches})
    else:
        # Show deltas for the same title/family while keeping all adapters disabled.
        related = [p for p in profiles if all(p["identity"][k] == identity[k]
                   for k in ("name", "publisher", "device_family", "title_id"))]
        result["differences"] = {p["id"]: {"identity": changes(p["identity"], identity),
                                  "files": changes(p["files"], files)} for p in related}
    return result


def probe(directory):
    catalog = json.loads(CATALOG.read_text(encoding="utf-8"))
    if catalog["schema"] != 1:
        raise ValueError("unsupported profile catalog schema")
    return assess(snapshot(directory), catalog["profiles"])
