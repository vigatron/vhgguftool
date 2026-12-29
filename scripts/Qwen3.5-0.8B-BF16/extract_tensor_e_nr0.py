#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Preset: извлечение только экспоненты (only-e) первого слоя тензора token_embd.weight для модели Qwen3.5-0.8B-bf16.
"""

import sys
from pathlib import Path

SCRIPTS_DIR = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(SCRIPTS_DIR))

from extract_tensor import run_extraction
from general_helper import resolve_repo_path


def main() -> int:
    model_file = resolve_repo_path("models", "Qwen3.5-0.8B-BF16.gguf")
    output = resolve_repo_path(
        "extracted", "Qwen3.5-0.8B-bf16", "Qwen3.5-0.8B-bf16.token_embd.weight_e_nr0.bin"
    )
    return run_extraction(model_file, "token_embd.weight", output, laynum=0, laycnt=1, only_e=True)


if __name__ == "__main__":
    sys.exit(main())
