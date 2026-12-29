#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Извлечь все 2-мерные тензоры блока 18 из .gguf модели vhgguftool.

Расположение:  scripts/Qwen3.5-0.8B-BF16/extract_blk18_2d_tensors.py
Результаты:    extracted/Qwen3.5-0.8B-BF16/blk.18.<tensor>.bin  (рядом в extracted/)

Использование:
   python3 extract_blk18_2d_tensors.py [путь_к_модели.gguf] [номер_блока]

Пример (запуск из папки скрипта):
   python3 extract_blk18_2d_tensors.py ../../models/Qwen3.5-0.8B-BF16.gguf 18
"""

import sys
from pathlib import Path

SCRIPT_DIR = Path(__file__).resolve().parent          # scripts/<gguf>/
REPO_ROOT = SCRIPT_DIR.parent.parent                    # корень репозитория
MODEL_KEY = SCRIPT_DIR.name                             # Qwen3.5-0.8B-BF16

DEFAULT_MODEL = REPO_ROOT / "models" / f"{MODEL_KEY}.gguf"
DEFAULT_BLOCK = 18
OUT_DIR = REPO_ROOT / "extracted" / MODEL_KEY           # extracted/<gguf>/

sys.path.insert(0, str(SCRIPT_DIR.parent))

from general_helper import (
    find_vhgguftool,
    build_block_argparser,
    extract_block_2d_tensors,
)


def main() -> int:
    parser = build_block_argparser(
        description="Извлечь все 2D тензоры блока из .gguf модели.",
        default_block=DEFAULT_BLOCK,
        default_model=DEFAULT_MODEL,
    )
    args = parser.parse_args()

    model_path = Path(args.model).resolve()
    if not model_path.is_file():
        print(f"Ошибка: файл модели не найден: {model_path}", file=sys.stderr)
        return 1

    tool = find_vhgguftool()
    print(f"==> Скрипт:     {__file__}")
    print(f"==> Модель:     {model_path}")
    print(f"==> Блок:       {args.block}")
    print(f"==> Выход:      {OUT_DIR}/")
    print(f"==> Инструмент: {tool}")
    print()

    count = extract_block_2d_tensors(
        tool, str(model_path), args.block, OUT_DIR, MODEL_KEY,
    )
    return 0 if count > 0 else 1


if __name__ == "__main__":
    sys.exit(main())
