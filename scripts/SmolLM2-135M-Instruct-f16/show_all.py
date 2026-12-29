#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Preset: show_all для модели SmolLM2-135M-Instruct-f16.
"""

import sys
from pathlib import Path

SCRIPTS_DIR = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(SCRIPTS_DIR))

from show_all import run_show_all
from general_helper import resolve_repo_path


def main() -> int:
    model_file = resolve_repo_path("models", "SmolLM2-135M-Instruct-f16.gguf")
    return run_show_all(model_file, verbose=False)


if __name__ == "__main__":
    sys.exit(main())
