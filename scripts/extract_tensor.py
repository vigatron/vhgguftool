#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Общий скрипт для извлечения данных тензора (-cmd-extract-tensordata).
Использование:
    python3 scripts/extract_tensor.py --model-file models/Qwen3.5-0.8B-bf16.gguf \
        --tensor-name token_embd.weight --output extracted/.../file.bin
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

logger = logging.getLogger("vhgguftool.scripts.extract_tensor")


def run_extraction(
    model_file: Path,
    tensor_name: str,
    output: Path = None,
    laynum: int = 0,
    laycnt: int = 1,
    only_e: bool = False,
    only_s: bool = False,
    only_m: bool = False,
    verbose: bool = False,
) -> int:
    setup_logging(verbose)
    require_file_exists(model_file, "Файл модели")
    model_name = model_file.stem

    output_file = output or (EXTRACTED_DIR / model_name / f"{model_name}.{tensor_name}.bin")
    output_file.parent.mkdir(parents=True, exist_ok=True)

    logger.info("Файл модели: %s", model_file)
    logger.info("Тензор: %s (laynum=%d, laycnt=%d)", tensor_name, laynum, laycnt)
    logger.info("Выходной файл: %s", output_file)

    cmd = [
        "-model-file", str(model_file),
        "-cmd-extract-tensordata",
        "-param-tensor-name", tensor_name,
        "-param-tensor-laynum", str(laynum),
        "-param-tensor-laycnt", str(laycnt),
        "-save-tensor-file", str(output_file),
    ]
    if only_e:
        cmd.append("-param-tensor-only-e")
    if only_s:
        cmd.append("-param-tensor-only-s")
    if only_m:
        cmd.append("-param-tensor-only-m")

    run_vhgguftool(cmd, check=True)
    logger.info("Готово: %s", output_file)
    return 0


def build_parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(
        description="Извлечь данные тензора из GGUF модели (-cmd-extract-tensordata)"
    )
    group = parser.add_mutually_exclusive_group(required=True)
    group.add_argument("--model-file", type=Path, help="Путь к .gguf файлу модели")
    group.add_argument("--model", type=str, help="Имя модели (без расширения) из папки models/")
    parser.add_argument("--tensor-name", type=str, required=True, help="Имя тензора (например token_embd.weight)")
    parser.add_argument("--output", type=Path, help="Путь к выходному файлу")
    parser.add_argument("--laynum", type=int, default=0, help="Начальный слой (по умолчанию 0)")
    parser.add_argument("--laycnt", type=int, default=1, help="Количество слоев, 0 = все (по умолчанию 1)")
    group_only = parser.add_mutually_exclusive_group()
    group_only.add_argument("--only-e", action="store_true", help="Только экспонента BF16")
    group_only.add_argument("--only-s", action="store_true", help="Только знак BF16")
    group_only.add_argument("--only-m", action="store_true", help="Только мантисса BF16")
    parser.add_argument("--verbose", action="store_true", help="Подробный вывод логов")
    return parser


def main() -> int:
    parser = build_parser()
    args = parser.parse_args()

    if args.model_file:
        model_file = args.model_file.resolve()
    else:
        model_file = find_model_file(args.model)

    return run_extraction(
        model_file,
        args.tensor_name,
        args.output,
        laynum=args.laynum,
        laycnt=args.laycnt,
        only_e=args.only_e,
        only_s=args.only_s,
        only_m=args.only_m,
        verbose=args.verbose,
    )


if __name__ == "__main__":
    sys.exit(main())
