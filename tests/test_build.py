#!/usr/bin/env python3
"""Smoke test for the built vhgguftool binary.

Requests the program version (``--version``), prints its output and reports the
program exit status. The script exits with the program's exit status (``0`` on
success) or ``1`` if the binary cannot be found or started.

Usage:
    python3 tests/test_build.py

The binary is resolved from ``VHGUFTOOL_BIN`` (if set) or ``build/vhgguftool``
relative to the repository root.
"""

from __future__ import annotations

import os
import re
import subprocess
import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent
DEFAULT_BINARY = REPO_ROOT / "build" / "vhgguftool"


def find_binary() -> Path:
    """Return the path to the vhgguftool executable."""
    env_bin = os.environ.get("VHGUFTOOL_BIN")
    if env_bin:
        candidate = Path(env_bin)
        if candidate.is_file():
            return candidate
        print(
            f"WARNING: VHGUFTOOL_BIN={env_bin} not found, trying {DEFAULT_BINARY}",
            file=sys.stderr,
        )

    if DEFAULT_BINARY.is_file():
        return DEFAULT_BINARY

    raise FileNotFoundError(
        f"vhgguftool binary not found at {DEFAULT_BINARY}; "
        "build the project or set VHGUFTOOL_BIN"
    )


def main() -> int:
    """Run ``--version`` and return the program exit status."""
    try:
        binary = find_binary()
    except FileNotFoundError as exc:
        print(f"ERROR: {exc}", file=sys.stderr)
        return 1

    try:
        result = subprocess.run(
            [str(binary), "--version"],
            capture_output=True,
            text=True,
            check=False,
        )
    except OSError as exc:
        print(f"ERROR: failed to run {binary}: {exc}", file=sys.stderr)
        return 1

    output = (result.stdout or "") + (result.stderr or "")
    if output:
        print(output, end="" if output.endswith("\n") else "\n")

    match = re.search(r"\bv?(\d+\.\d+\.\d+)\b", result.stdout or "")
    if match:
        print(f"Version: {match.group(0)}")

    status = result.returncode
    verdict = "OK" if status == 0 else "FAIL"
    print(f"Program exit status: {status} ({verdict})")

    return status if status >= 0 else 1


if __name__ == "__main__":
    sys.exit(main())
