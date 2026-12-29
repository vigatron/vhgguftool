#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Общий вспомогательный модуль для скриптов vhgguftool.
Содержит constantes, пути к ресурсам, запуск бинарника, парсинг списка тензоров,
извлечение данных тензоров и вспомогательные функции для скриптов извлечения блоков.
"""

import argparse
import logging
import os
import re
import subprocess
from datetime import datetime, timezone
from pathlib import Path

# Корень репозитория: scripts/ -> ..
REPO_ROOT = Path(__file__).resolve().parent.parent
BUILD_DIR = REPO_ROOT / "build"
VHGUFTOOL_BIN = BUILD_DIR / "vhgguftool"
MODELS_DIR = REPO_ROOT / "models"
MODEL_DIR = REPO_ROOT / "model"  # альтернативная папка (без s) для некоторых модели
EXTRACTED_DIR = REPO_ROOT / "extracted"

logger = logging.getLogger("vhgguftool.scripts")

# ggml_type -> байт на элемент (не-квантованные типы)
TYPE_BYTES = {
    0: 4,   # F32
    1: 2,   # F16
    30: 2,  # BF16
}


def setup_logging(verbose: bool = False) -> None:
    """Настройка единого логгера для скриптов."""
    level = logging.DEBUG if verbose else logging.INFO
    logging.basicConfig(
        level=level,
        format="%(asctime)s [%(levelname)s] %(name)s: %(message)s",
        datefmt="%Y-%m-%d %H:%M:%S",
    )


def resolve_repo_path(*parts) -> Path:
    """Сборка абсолютного пути относительно корня репозитория."""
    return REPO_ROOT.joinpath(*parts)


def find_model_file(model_name: str) -> Path:
    """
    Поиск файла модели по имени (без расширения).
    Ищет в models/<name>.gguf и model/<name>.gguf (без учёта регистра расширения).
    """
    candidates = [
        MODELS_DIR / f"{model_name}.gguf",
        MODEL_DIR / f"{model_name}.gguf",
    ]
    for cand in candidates:
        if cand.is_file():
            return cand.resolve()
    # Fallback: поиск без учёта регистра расширения (.GGUF, .Gguf и т.п.)
    for search_dir in (MODELS_DIR, MODEL_DIR):
        if not search_dir.is_dir():
            continue
        for entry in search_dir.iterdir():
            if entry.is_file() and entry.stem == model_name and entry.suffix.lower() == ".gguf":
                return entry.resolve()
    raise FileNotFoundError(
        f"Модель '{model_name}' не найдена. Проверьте {MODELS_DIR} или {MODEL_DIR}."
    )


def find_vhgguftool() -> Path:
    """
    Поиск бинарника vhgguftool.
    Сначала проверяет build/vhgguftool относительно корня репозитория,
    затем переменную окружения VHGUFTOOL_BIN.
    """
    env_bin = os.environ.get("VHGUFTOOL_BIN")
    if env_bin:
        p = Path(env_bin)
        if p.is_file():
            return p
        logger.warning("VHGUFTOOL_BIN=%s не найден, пробуем стандартный путь", env_bin)

    if VHGUFTOOL_BIN.is_file():
        return VHGUFTOOL_BIN

    raise FileNotFoundError(
        f"Бинарник vhgguftool не найден по пути {VHGUFTOOL_BIN}. "
        "Соберите проект (cmake --build build) или задайте VHGUFTOOL_BIN."
    )


def require_file_exists(path: Path, description: str = "файл") -> None:
    """Валидация наличия файла с понятной ошибкой."""
    if not path.is_file():
        raise FileNotFoundError(f"{description} не найден: {path}")


def run_vhgguftool(args_list: list, check: bool = True, cwd: Path = None, stdout_file: Path = None) -> subprocess.CompletedProcess:
    """
    Запуск vhgguftool с переданным списком аргументов.
    Если stdout_file задан, перенаправляет стандартный вывод в этот файл.
    """
    bin_path = find_vhgguftool()
    cmd = [str(bin_path)] + [str(a) for a in args_list]
    logger.debug("Запуск: %s", " ".join(cmd))

    stdout_handle = None
    if stdout_file:
        stdout_file.parent.mkdir(parents=True, exist_ok=True)
        stdout_handle = open(stdout_file, "w", encoding="utf-8", errors="replace")

    try:
        result = subprocess.run(
            cmd,
            cwd=str(cwd) if cwd else None,
            stdout=stdout_handle if stdout_handle else subprocess.PIPE,
            stderr=subprocess.PIPE,
            text=True,
        )
    finally:
        if stdout_handle:
            stdout_handle.close()

    if check and result.returncode != 0:
        logger.error(
            "vhgguftool завершён с кодом %d\nstderr: %s",
            result.returncode, result.stderr,
        )
        raise subprocess.CalledProcessError(result.returncode, cmd, result.stdout, result.stderr)
    return result


# ---------------------------------------------------------------------------
# Парсинг вывода -show-tensors-list
# ---------------------------------------------------------------------------
def parse_tensors_list(tool: Path, model_path: str):
    """
    Запускает vhgguftool -show-tensors-list и возвращает список тензоров.
    Каждый элемент: dict(name, shape_str, dims (tuple), type_code, dims_count)
    """
    result = subprocess.run(
        [str(tool), "-model-file", model_path, "-show-tensors-list"],
        capture_output=True,
        text=True,
        check=True,
    )

    tensors = []
    name = None
    shape_str = None
    type_code = None

    name_re = re.compile(r"^(blk\.\d+\..+)\s*$")
    shape_re = re.compile(r"^\s*shape=\[([^\]]*)\]\s*$")
    type_re = re.compile(r"^\s*ggml_type=(\d+)\s*$")

    for line in result.stdout.splitlines():
        m = name_re.match(line)
        if m:
            if name is not None:
                tensors.append(_finalize_tensor(name, shape_str, type_code))
            name = m.group(1)
            shape_str = None
            type_code = None
            continue

        if name is not None:
            m = shape_re.match(line)
            if m:
                shape_str = m.group(1)
                continue

            m = type_re.match(line)
            if m:
                type_code = int(m.group(1))
                continue

    if name is not None:
        tensors.append(_finalize_tensor(name, shape_str, type_code))

    return tensors


def _finalize_tensor(name, shape_str, type_code):
    dims = ()
    dims_count = 0
    if shape_str:
        parts = [p.strip() for p in shape_str.split(",")]
        dims = tuple(int(p) for p in parts if p)
        dims_count = len(dims)
    return {
        "name": name,
        "shape_str": shape_str,
        "dims": dims,
        "type_code": type_code,
        "dims_count": dims_count,
    }


# ---------------------------------------------------------------------------
# Извлечение одного тензора
# ---------------------------------------------------------------------------
def extract_tensor(tool: Path, model_path: str, tensor_name: str, out_file: Path):
    """
    Запускает vhgguftool -cmd-extract-tensordata с laycnt=0 (весь тензор).
    Возвращает True при успехе.
    """
    cmd = [
        str(tool),
        "-model-file", model_path,
        "-cmd-extract-tensordata",
        "-param-tensor-name", tensor_name,
        "-param-tensor-laynum", "0",
        "-param-tensor-laycnt", "0",
        "-save-tensor-file", str(out_file),
    ]
    try:
        subprocess.run(cmd, capture_output=True, text=True, check=True)
        return True
    except subprocess.CalledProcessError as exc:
        logger.warning(
            "ошибка извлечения %s: %s", tensor_name, exc.stderr.strip(),
        )
        return False


# ---------------------------------------------------------------------------
# Основной поток: извлечение всех 2D-тензоров блока
# ---------------------------------------------------------------------------
def extract_block_2d_tensors(tool: Path, model_path: str, block: int,
                             out_dir: Path, model_key: str):
    """
    Извлекает все 2D-тензоры блока <block> из модели.
    Результаты: out_dir/blk.<block>.<tensor>.bin
    Пишет манифест out_dir/manifest_blk<block>.txt.
    Возвращает количество успешно извлечённых тензоров.
    """
    out_dir.mkdir(parents=True, exist_ok=True)

    # 1. Список тензоров
    tensors = parse_tensors_list(tool, model_path)

    # 2. Фильтр: только blk.<BLOCK>.* и только 2D
    block_prefix = f"blk.{block}."
    selected = [t for t in tensors
                if t["name"].startswith(block_prefix) and t["dims_count"] == 2]

    if not selected:
        print(f"Нет 2D тензоров блока {block} в модели {model_key}.")
        return 0

    # 3. Манифест
    manifest_path = out_dir / f"manifest_blk{block}.txt"
    count = 0
    with open(manifest_path, "w", encoding="utf-8") as mf:
        mf.write(f"model={model_path}\n")
        mf.write(f"block={block}\n")
        mf.write("mode=2d_only\n")
        mf.write(f"extracted_at={datetime.now(timezone.utc).strftime('%Y-%m-%dT%H:%M:%SZ')}\n")
        mf.write("\n")

        for t in selected:
            dim0, dim1 = t["dims"]
            bpe = TYPE_BYTES.get(t["type_code"], 0)
            expected = dim0 * dim1 * bpe
            out_file = out_dir / f"{t['name']}.bin"

            print(f"  [extract] {t['name']}  shape=[{t['shape_str']}] "
                  f"type={t['type_code']} bpe={bpe}  ->  {out_file.name}  "
                  f"(expect {expected} bytes)")

            ok = False
            if bpe == 0:
                print(f"  [skip]  {t['name']} — Unsupported element type")
            else:
                ok = extract_tensor(tool, model_path, t["name"], out_file)

            if ok and out_file.exists() and out_file.stat().st_size == expected:
                status = "ok"
                count += 1
            else:
                actual = out_file.stat().st_size if out_file.exists() else 0
                status = "FAIL"
                print(f"  [warn]  размер не совпадает: ожидалось {expected}, "
                      f"получено {actual}")

            mf.write(
                f"{t['name']} shape=[{t['shape_str']}] dims=2 "
                f"type={t['type_code']} bpe={bpe} bytes={expected} "
                f"file={out_file} status={status}\n"
            )

    print()
    print(f"==> Готово. Извлечено 2D-тензоров блока {block}: {count}")
    print(f"==> Папка:    {out_dir}/")
    print(f"==> Манифест: {manifest_path}")
    return count


# ---------------------------------------------------------------------------
# Построитель argparse для скриптов блоков
# ---------------------------------------------------------------------------
def build_block_argparser(description: str, default_block: int,
                          default_model: Path) -> argparse.ArgumentParser:
    """
    Построить парсер аргументов командной строки для скрипта извлечения блока.
    Аргументы: model (путь к .gguf), block (номер блока).
    """
    parser = argparse.ArgumentParser(description=description)
    parser.add_argument(
        "model",
        nargs="?",
        default=str(default_model),
        help="Путь к .gguf файлу модели",
    )
    parser.add_argument(
        "block",
        nargs="?",
        type=int,
        default=default_block,
        help="Номер блока (по умолчанию %(default)s)",
    )
    return parser
