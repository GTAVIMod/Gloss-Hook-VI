"""Read VIctory's text tracing output without attaching to a title or host process."""
import re


ANSI = re.compile(r"\x1b\[[0-9;]*m")
PRESENT = re.compile(r"(?:^|\s)DEBUG\s+victory_gpu::frame:\s+present\s+token=(\d+)\s*$")
METER = re.compile(r"(?:^|\s)INFO\s+victory_gpu::host:\s+indirect mesh dispatches: the largest group count asked for \d+\b")


def events(lines, kind, limit):
    if kind not in ("present", "meter") or not 1 <= limit <= 10000:
        raise ValueError("select present or meter and a limit between 1 and 10000")
    count = 0
    for line in lines:
        line = ANSI.sub("", line)
        match = (PRESENT if kind == "present" else METER).search(line)
        if match:
            token = int(match[1]) if kind == "present" else None
            if token is not None and token > (1 << 64) - 1:
                continue
            yield token
            count += 1
            if count == limit:
                return
    if not count:
        raise ValueError(f"no VIctory {kind} records in supplied trace")
