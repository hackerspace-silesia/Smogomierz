#!/usr/bin/env python3
"""Smogly / Smogomierz template sanity check.

Guards against a class of bugs where a web-panel page silently stops rendering:
ESPAsyncWebServer's template processor stores the placeholder name (the text
between the two '\''%'\'' delimiters, braces included) in a buffer limited by
TEMPLATE_PARAM_NAME_LENGTH (32 bytes in every released version of the library).
A placeholder longer than that is handed to the page callback TRUNCATED, so the
firmware handler never matches it, the page is emitted half-raw and the rest of
the form (including the Save button) disappears.

Run from the repository root (or in CI before building):

    python tools/check_templates.py

Exit code 0 = OK, 1 = problems found.
"""
import glob
import os
import re
import sys

LIMIT = 32  # TEMPLATE_PARAM_NAME_LENGTH in ESPAsyncWebServer
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
HTML_DIR = os.path.join(ROOT, "html")
SERVER = os.path.join(ROOT, "src", "smogly_asyncwebserver.h")


def strip_comments(code: str) -> str:
    """Remove // and /* */ comments but keep string/char literals intact."""
    out, i, n = [], 0, len(code)
    while i < n:
        c = code[i]
        if c in "\"'":
            j = i + 1
            while j < n:
                if code[j] == "\\":
                    j += 2
                    continue
                if code[j] == c:
                    j += 1
                    break
                j += 1
            out.append(code[i:j])
            i = j
            continue
        if c == "/" and i + 1 < n and code[i + 1] == "/":
            j = code.find("\n", i)
            if j < 0:
                break
            out.append("\n")
            i = j + 1
            continue
        if c == "/" and i + 1 < n and code[i + 1] == "*":
            j = code.find("*/", i + 2)
            out.append("\n" * code.count("\n", i, j if j >= 0 else n))
            i = (j + 2) if j >= 0 else n
            continue
        out.append(c)
        i += 1
    return "".join(out)


def main() -> int:
    placeholders = {}
    for path in sorted(glob.glob(os.path.join(HTML_DIR, "*.h"))):
        text = open(path, encoding="utf-8", errors="replace").read()
        # ignore commented-out lines (author notes like "// %{OLD_PLACEHOLDER}%")
        text = "".join(ln for ln in text.splitlines(keepends=True)
                        if not ln.lstrip().startswith("//"))
        for m in re.finditer(r"%(\{[^{}%]*\})%", text):
            placeholders.setdefault(m.group(1), set()).add(os.path.basename(path))

    server = strip_comments(open(SERVER, encoding="utf-8", errors="replace").read())
    callback = set(re.findall(r'var\s*==\s*(?:F\()?\s*"(\{[^"]*\})"?', server))
    replaced = set(re.findall(r'\.replace\(\s*(?:F\()?\s*"(\{[^"]*\})"', server))
    handled = callback | replaced

    errors = []
    for token, files in sorted(placeholders.items()):
        where = ", ".join(sorted(files))
        if len(token) > LIMIT:
            errors.append(
                f"placeholder {token} is {len(token)} chars (limit {LIMIT}); "
                f"the firmware would only see {token[:LIMIT]!r} -- shorten the name ({where})"
            )
            continue
        if token not in handled:
            errors.append(f"placeholder {token} has no handler in {os.path.basename(SERVER)} ({where})")

    if errors:
        print(f"Template check FAILED: {len(errors)} problem(s)")
        for e in errors:
            print("  -", e)
        return 1
    print(f"Template check OK: {len(placeholders)} placeholders, all <= {LIMIT} chars and handled")
    return 0


if __name__ == "__main__":
    sys.exit(main())
