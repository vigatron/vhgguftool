#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Общий скрипт для вывода всей информации о модели (-show-all).
Использование:
    python3 scripts/show_all.py --model-file models/Qwen3.5-0.8B-bf16.gguf
    python3 scripts/show_all.py --model Qwen3.5-0.8B-bf16
"""

import argparse
import logging
import sys
from pathlib import Path

SCRIPTS_DIR = Path(__file__).resolve().parent
sys.path.insert(0, str(SCRIPTS_DIR))

from general_helper import (
    EXTRACTED_DIR,
    find_model_file,
    require_file_exists,
    run_vhgguftool,
    setup_logging,
)

logger = logging.getLogger("vhgguftool.scripts.show_all")


def run_show_all(model_file: Path, output: Path = None, verbose: bool = False) -> int:
    setup_logging(verbose)
    require_file_exists(model_file, "Файл модели")
    model_name = model_file.stem

    output_file = output or (EXTRACTED_DIR / model_name / f"{model_name}.txt")
    output_file.parent.mkdir(parents=True, exist_ok=True)

    logger.info("Файл модели: %s", model_file)
    logger.info("Выходной файл: %s", output_file)

    run_vhgguftool(
        ["-model-file", str(model_file), "-show-all"],
        stdout_file=output_file,
        check=True,
    )
    logger.info("Готово: %s", output_file)
    return 0


def build_parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(
        description="Показать всю информацию о модели GGUF (-show-all)"
    )
    group = parser.add_mutually_exclusive_group(required=True)
    group.add_argument("--model-file", type=Path, help="Путь к .gguf файлу модели")
    group.add_argument("--model", type=str, help="Имя модели (без расширения) из папки models/")
    parser.add_argument(
        "--output",
        type=Path,
        help="Путь к выходному файлу (по умолчанию extracted/<model>/<model>.txt)",
    )
    parser.add_argument("--verbose", action="store_true", help="Подробный вывод логов")
    return parser


def main() -> int:
    parser = build_parser()
    args = parser.parse_args()

    if args.model_file:
        model_file = args.model_file.resolve()
    else:
        model_file = find_model_file(args.model)

    return run_show_all(model_file, args.output, args.verbose)


if __name__ == "__main__":
    sys.exit(main())
