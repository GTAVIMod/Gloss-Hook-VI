"""Generate the Xbox 1.0.2.1 native catalog and C++17 wrappers from the reviewed JSON."""

import argparse
from collections import Counter
import csv
from dataclasses import dataclass
from hashlib import sha256
from io import StringIO
import json
from pathlib import Path
import re
import sys


ROOT = Path(__file__).resolve().parent.parent
SOURCE_COMMIT = "78032d49a1e67941f370962707bb324670f82ca1"
SOURCE_SHA256 = "b8a5afe3d9e72d726ca7f6d8875581bc96a86ce4dea9a2c6b87c3e79190ad85b"
BUILD = "1.0.2.1"
BUILD_KEY = 1794606036
HEADER = Path("include/natives.h")
CATALOG = Path("profiles/xbox-1.0.2.1-natives.tsv")

ATTRIBUTION = (
    f"Source: modpapi/scripthook-vi, Xbox {BUILD} native database, commit {SOURCE_COMMIT}",
    f"https://github.com/modpapi/scripthook-vi/tree/{SOURCE_COMMIT}",
    f"Source JSON SHA-256: {SOURCE_SHA256}",
    "License for derived data: Creative Commons Attribution 4.0 International (CC BY 4.0)",
    "https://creativecommons.org/licenses/by/4.0/",
)

WRAPPER_CONFIDENCE = {"verified-high", "verified-medium", "verified-descriptive", "corroborated"}
HANDLE_TYPES = {"Cam", "Blip", "Interior", "ScrHandle", "ItemSet"}
HANDLE_REVIEW = ROOT / "profiles/xbox-1.0.2.1-handle-abi.tsv"
CPP_TYPES = {
    **{name: (f"shvi::natives::{name}", 1) for name in HANDLE_TYPES},
    "int": ("int32_t", 1),
    "BOOL": ("bool", 1),
    "float": ("float", 1),
    "Hash": ("uint32_t", 1),
    "Entity": ("shvi::natives::Entity", 2),
    "Ped": ("shvi::natives::Ped", 2),
    "Vehicle": ("shvi::natives::Vehicle", 2),
    "Object": ("shvi::natives::Object", 2),
    "Vector3": ("shvi::natives::Vector3", 2),
}

HASH = re.compile(r"0x[0-9A-F]{16}")
SOURCE_NAMESPACE = re.compile(r"[A-Z_][A-Z0-9_]*")
SOURCE_NAME = re.compile(r"[A-Z_][A-Z0-9_]*|_0x[0-9A-F]{16}")
SOURCE_TYPE = re.compile(r"(?:const )?[A-Za-z_][A-Za-z0-9_]*(?:\*|\[[0-9]+\])?")
SOURCE_PARAM = re.compile(r"[A-Za-z_][A-Za-z0-9_]*")
CPP_NAME = re.compile(r"[A-Z][A-Z0-9]*(?:_[A-Z0-9]+)*")
CONFIDENCE = re.compile(r"[a-z]+(?:-[a-z]+)*")
NETWORK_NAME = re.compile(
    r"(?:^|_)(?:NET|NETWORK|NETWORKED|ONLINE|MULTIPLAYER|MATCHMAKING|LOBBY|SESSION|"
    r"LEADERBOARD|CLOUD|TELEMETRY|REPLICATION|HOST_MIGRATION|SCRIPT_EVENT)(?:_|$)"
)
# These Windows SDK macro spellings can also pass CPP_NAME.
WINDOWS_MACROS = {
    "APIENTRY", "CALLBACK", "CONST", "DELETE", "ERROR", "FALSE", "FAR", "IN", "NEAR",
    "NULL", "OPTIONAL", "OUT", "STRICT", "TEXT", "TRUE", "VOID", "WINAPI", "WINAPIV",
}


@dataclass(frozen=True)
class Parameter:
    type_name: str
    name: str
    cells: int
    evidence: str


@dataclass(frozen=True)
class Native:
    namespace: str
    native_hash: str
    name: str
    return_type: str
    params: tuple[Parameter, ...]
    argc: int
    retc: int
    confidence: str
    comment: str
    return_evidence: str
    has_uncertain_metadata: bool


def unique_object(pairs):
    result = {}
    for key, value in pairs:
        if key in result:
            raise ValueError(f"duplicate JSON key {key!r}")
        result[key] = value
    return result


def read_count(vi, key):
    count = vi.get(key)
    if type(count) is not int or not 0 <= count <= 0xffffffff:
        raise ValueError(f"invalid {key}")
    return count


def read_text(record, key, pattern=None):
    value = record.get(key)
    if not isinstance(value, str) or (pattern is not None and not pattern.fullmatch(value)):
        raise ValueError(f"invalid {key}")
    return value


def parse_native(namespace, native_hash, record):
    if not HASH.fullmatch(native_hash) or not isinstance(record, dict):
        raise ValueError("expected a full 64-bit hash and a native object")
    if record.get("build") != BUILD:
        raise ValueError(f"expected build {BUILD}")
    vi = record.get("vi")
    params = record.get("params")
    if not isinstance(vi, dict) or not isinstance(params, list):
        raise ValueError("expected vi metadata and a params array")

    argc = read_count(vi, "argc")
    retc = read_count(vi, "retc")
    cells = vi.get("cells")
    evidence = vi.get("param_evidence")
    if (not isinstance(cells, list) or len(cells) != len(params)
            or any(type(width) is not int or width < 1 for width in cells) or sum(cells) != argc):
        raise ValueError("parameter cells do not match params and argc")
    if (not isinstance(evidence, list) or len(evidence) != len(params)
            or any(not isinstance(note, str) for note in evidence)):
        raise ValueError("param_evidence does not match params")

    parameters = []
    for param, width, note in zip(params, cells, evidence):
        if not isinstance(param, dict):
            raise ValueError("expected a parameter object")
        parameters.append(Parameter(read_text(param, "type", SOURCE_TYPE),
                                    read_text(param, "name", SOURCE_PARAM), width, note))
    return Native(
        namespace=namespace,
        native_hash=native_hash,
        name=read_text(record, "name", SOURCE_NAME),
        return_type=read_text(record, "return_type", SOURCE_TYPE),
        params=tuple(parameters),
        argc=argc,
        retc=retc,
        confidence=read_text(vi, "confidence", CONFIDENCE),
        comment=read_text(record, "comment"),
        return_evidence=read_text(vi, "return_evidence"),
        has_uncertain_metadata=bool(vi.get("stub") or vi.get("candidates")
                                    or vi.get("namespace_guessed")),
    )


def load_natives(path):
    source = path.read_bytes()
    digest = sha256(source).hexdigest()
    if digest != SOURCE_SHA256:
        raise ValueError(f"unexpected database SHA-256 {digest}; expected {SOURCE_SHA256}")
    database = json.loads(source, object_pairs_hook=unique_object)
    if not isinstance(database, dict) or not database:
        raise ValueError("expected an object keyed by namespace")

    records = []
    hashes = set()
    for namespace, entries in sorted(database.items()):
        if not SOURCE_NAMESPACE.fullmatch(namespace) or not isinstance(entries, dict) or not entries:
            raise ValueError(f"invalid namespace {namespace!r}")
        for native_hash, record in sorted(entries.items()):
            try:
                if native_hash in hashes:
                    raise ValueError("hash appears in multiple namespaces")
                records.append(parse_native(namespace, native_hash, record))
                hashes.add(native_hash)
            except ValueError as error:
                raise ValueError(f"{namespace}/{native_hash}: {error}") from error
    return records


def wrap_native(native, names):
    if (native.confidence not in WRAPPER_CONFIDENCE or native.has_uncertain_metadata
            or names[native.name] != 1 or not CPP_NAME.fullmatch(native.name)
            or not CPP_NAME.fullmatch(native.namespace) or native.name in WINDOWS_MACROS
            or native.namespace in WINDOWS_MACROS):
        return False
    if NETWORK_NAME.search(native.namespace) or NETWORK_NAME.search(native.name):
        return False
    if "differs: check before use" in native.comment.casefold():
        return False
    if native.return_evidence in {"wrapper:i64", "wrapper:constant"}:
        return False

    _, return_width = CPP_TYPES.get(native.return_type, (None, 0))
    if native.retc != return_width or (return_width == 0 and native.return_type != "void"):
        return False

    parameter_names = {param.name for param in native.params}
    if len(parameter_names) != len(native.params):
        return False
    if any("__" in name or name.startswith("_") for name in parameter_names):
        return False
    for param in native.params:
        if param.type_name not in CPP_TYPES:
            return False
        _, width = CPP_TYPES[param.type_name]
        if param.cells != width or (width == 1 and param.evidence.split(" | ", 1)[0] == "wrapper:i64"):
            return False
    return True


def handle_slots(native):
    offset = 0
    slots = []
    for param in native.params:
        if param.type_name in HANDLE_TYPES:
            slots.append(offset)
        offset += param.cells
    return slots


def check_handle_review(wrappers):
    # Match projected C++ declarations against the independent per-hash Xbox
    # observations. A hash appearing somewhere else in the PE is insufficient.
    expected = {}
    for native in wrappers:
        slots = handle_slots(native)
        signed_result = native.return_type in HANDLE_TYPES
        if slots or signed_result:
            expected[native.native_hash] = (f"{native.namespace}::{native.name}",
                                            ",".join(map(str, slots)), str(int(signed_result)))
    with HANDLE_REVIEW.open(encoding="utf-8", newline="") as stream:
        rows = csv.reader(stream, delimiter="\t")
        if next(rows, []) != ["hash", "native", "input_i32_slots", "signed_i32_result"]:
            raise ValueError(f"invalid review header in {HANDLE_REVIEW.name}")
        for row in rows:
            if len(row) != 4 or expected.pop(row[0], None) != tuple(row[1:]):
                raise ValueError(f"handle ABI differs from the Xbox review at line {rows.line_num}: {row}")
    if expected:
        raise ValueError(f"missing Xbox handle review for {', '.join(sorted(expected))}")


def provenance(changes):
    return ["// Generated by tools/generate_natives.py.",
            *(f"// {line}" for line in ATTRIBUTION),
            *(f"// {line}" for line in changes), ""]


def render_catalog(natives):
    stream = StringIO(newline="")
    writer = csv.writer(stream, delimiter="\t", lineterminator="\n")
    writer.writerow(("hash", "namespace", "name", "signature", "argc", "retc", "cells",
                     "confidence", "catalog_attribution"))
    # Store catalog-wide attribution in the first data row so readers can use
    # the first line as a TSV header and count records without skipping comments.
    attribution = " | ".join((
        *ATTRIBUTION,
        "Changes: flattened and sorted by namespace and hash, formatted source signatures, "
        "and retained selected metadata with original confidence labels.",
    ))
    for native in natives:
        params = ", ".join(f"{param.type_name} {param.name}" for param in native.params)
        signature = f"{native.return_type} {native.name}({params})"
        cells = json.dumps([param.cells for param in native.params], separators=(",", ":"))
        writer.writerow((native.native_hash, native.namespace, native.name, signature,
                         native.argc, native.retc, cells, native.confidence, attribution))
        attribution = ""
    return stream.getvalue()


def format_args(args, indent, suffix):
    lines = []
    line = indent
    for index, arg in enumerate(args):
        token = arg + ("," if index < len(args) - 1 else suffix)
        if line != indent and len(line) + len(token) + 1 > 100:
            lines.append(line)
            line = indent
        line += (" " if line != indent else "") + token
    return [*lines, line]


def render_wrapper(native):
    declarations = ["shvi_context* context"]
    forwarded = ["context", f"UINT64_C({BUILD_KEY})", f"UINT64_C({native.native_hash})"]
    helper = "call_void"
    for param in native.params:
        declarations.append(f"{CPP_TYPES[param.type_name][0]} arg_{param.name}")
    if native.retc:
        declarations.append(f"{CPP_TYPES[native.return_type][0]}& out")
        forwarded.append("out")
        helper = "call_result"
    forwarded.extend(f"arg_{param.name}" for param in native.params)

    declaration = f"inline shvi_status {native.name}("
    one_line = declaration + ", ".join(declarations) + ") noexcept {"
    if len(one_line) <= 100:
        signature = [one_line]
    else:
        signature = [declaration, *format_args(declarations, "    ", ") noexcept {")]
    notes = [f"// Source confidence: {native.confidence}"]
    slots = handle_slots(native)
    if slots:
        notes.append("// Xbox PE: 32-bit handle input at VM cell(s) " + ", ".join(map(str, slots)) + ".")
    if native.return_type in HANDLE_TYPES:
        notes.append("// Xbox PE: signed 32-bit handle result in one VM cell.")
    return [
        *notes,
        *signature,
        f"    return shvi::native_detail::{helper}(",
        *format_args(forwarded, "        ", ");"),
        "}",
        "",
    ]


def render_header(wrappers):
    lines = provenance((
        "Changes: selected reviewed signatures and mapped native types to the SDK's C++17 types.",
        "Each selected native retains its source confidence label.",
    ))
    lines.extend((
        "// clang-format off",
        "#ifndef SHVI_NATIVES_H",
        "#define SHVI_NATIVES_H",
        "",
        '#include "shvi/native_call.hpp"',
        "",
        "#include <stdint.h>",
        "",
    ))
    namespace = None
    for native in wrappers:
        if native.namespace != namespace:
            if namespace is not None:
                lines.extend((f"}}  // namespace shvi::natives::{namespace}", ""))
            namespace = native.namespace
            lines.extend((f"namespace shvi::natives::{namespace} {{", ""))
        lines.extend(render_wrapper(native))
    if namespace is not None:
        lines.extend((f"}}  // namespace shvi::natives::{namespace}", ""))
    lines.extend(("#endif  // SHVI_NATIVES_H", "// clang-format on"))
    return "\n".join(lines) + "\n"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("database", type=Path, help="path to the offline JSON snapshot")
    parser.add_argument("--check", action="store_true", help="verify both generated files without writing")
    args = parser.parse_args()

    try:
        natives = load_natives(args.database)
        names = Counter(native.name for native in natives)
        wrappers = [native for native in natives if wrap_native(native, names)]
        check_handle_review(wrappers)
        outputs = {HEADER: render_header(wrappers), CATALOG: render_catalog(natives)}
        stale = []
        for relative_path, content in outputs.items():
            path = ROOT / relative_path
            expected = content.encode("utf-8")
            if args.check:
                try:
                    current = path.read_bytes().replace(b"\r\n", b"\n")
                except FileNotFoundError:
                    current = None
                if current != expected:
                    stale.append(relative_path.as_posix())
            else:
                path.write_bytes(expected)
    except (OSError, ValueError) as error:
        print(f"{parser.prog}: {error}", file=sys.stderr)
        return 1

    if stale:
        print(f"{parser.prog}: stale or missing output: {', '.join(stale)}", file=sys.stderr)
        return 1
    action = "Verified" if args.check else "Generated"
    print(f"{action} {len(wrappers)} wrappers and {len(natives)} catalog records.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
