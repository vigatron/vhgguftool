#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Preset: show_all для модели Qwen3.5-9B-Q4_K_S.
"""

import sys
from pathlib import Path

SCRIPTS_DIR = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(SCRIPTS_DIR))

from show_all import run_show_all
from general_helper import resolve_repo_path


def main() -> int:
    model_file = resolve_repo_path("models", "Qwen3.5-9B-Q4_K_S.gguf")
    return run_show_all(model_file, verbose=False)


if __name__ == "__main__":
    sys.exit(main())
