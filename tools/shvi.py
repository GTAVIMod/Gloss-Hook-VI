"""Script Hook VI console entry point for local Xbox packages."""
import argparse
from contextlib import nullcontext
import json
import sys
from xml.etree.ElementTree import ParseError

from xbox_package import probe, snapshot


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest="command", required=True)
    for name, help_text in (("probe", "compare the Xbox package to reviewed profiles"),
                            ("snapshot", "print measured identity and file hashes for review"),
                            ("run-sample", "run the SDK sample in a local package host"),
                            ("run-plugin", "run an explicitly selected SDK plugin in the local host"),
                            ("run-plugins", "scan a directory and run its SDK ASI plugins"),
                            ("from-trace", "drive plugin ticks using VIctory text records from file or stdin")):
        command = commands.add_parser(name, help=help_text)
        command.add_argument("directory", help="path to the unpacked Xbox package")
        if name == "from-trace":
            command.add_argument("trace", help="UTF-8 log file, or - to stream stdin")
            command.add_argument("--event", choices=("present", "meter"), required=True)
            plugins = command.add_mutually_exclusive_group()
            plugins.add_argument("--plugin", help="trusted SDK plugin file (default: bundled counter)")
            plugins.add_argument("--asi-dir", help="trusted directory to scan for SDK ASI plugins")
        if name == "run-plugin":
            command.add_argument("plugin", help="path to a trusted Windows x64 SDK plugin file")
        if name == "run-plugins":
            command.add_argument("--asi-dir", help="trusted directory to scan (default: package root)")
        if name in ("run-sample", "run-plugin", "run-plugins", "from-trace"):
            command.add_argument("--bin-dir", required=True, help="trusted directory containing the runtime DLL")
            command.add_argument("--ticks", type=int, default=3, metavar="N")
    args = parser.parse_args()
    try:
        if args.command == "snapshot":
            report = snapshot(args.directory)
            code = 0
        else:
            report = probe(args.directory)
            code = 0 if report["status"] == "recognized" else 2
            if code == 0 and args.command in ("run-sample", "run-plugin", "run-plugins", "from-trace"):
                from package_host import run_plugin, run_plugins
                if args.command == "from-trace":
                    from victory_trace import events
                    source = nullcontext(sys.stdin) if args.trace == "-" else open(args.trace, encoding="utf-8-sig")
                    with source as stream:
                        tokens = events(stream, args.event, args.ticks)
                        if args.asi_dir is None:
                            result = run_plugin(report, args.bin_dir, args.ticks, args.plugin, event_tokens=tokens)
                        else:
                            result = run_plugins(report, args.bin_dir, args.ticks, args.asi_dir, event_tokens=tokens)
                    result["event"] = args.event
                    report["trace"] = result
                elif args.command == "run-plugins":
                    asi_dir = args.directory if args.asi_dir is None else args.asi_dir
                    result = run_plugins(report, args.bin_dir, args.ticks, asi_dir)
                    report["plugins"] = result
                else:
                    section = "sample" if args.command == "run-sample" else "plugin"
                    result = run_plugin(report, args.bin_dir, args.ticks, getattr(args, "plugin", None))
                    report[section] = result
                if result.get("failed", 0):
                    code = 1
    except (OSError, ValueError, ParseError, RuntimeError, AttributeError) as exc:
        report = {"status": "error", "message": str(exc)}
        code = 1
    print(json.dumps(report, indent=2, ensure_ascii=True))
    return code


if __name__ == "__main__":
    sys.exit(main())
