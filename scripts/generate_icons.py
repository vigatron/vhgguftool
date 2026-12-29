#!/usr/bin/env python3
"""Генерация src/iconsdb/vhiconsdb.cpp из SVG-файлов папки icons.

Скрипт читает файлы icons/icon<XX><name>.svg, упаковывает их содержимое
в C++-массивы и формирует таблицу иконок класса VHIconsDB.
Идентификатор иконки (id) — часть <name> имени файла без префикса icon<XX>.

Пример запуска:
    python3 scripts/generate_icons.py
    python3 scripts/generate_icons.py --icons-dir icons --output src/iconsdb/vhiconsdb.cpp
"""

from __future__ import annotations

import argparse
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DEFAULT_ICONS_DIR = ROOT / "icons"
DEFAULT_OUTPUT = ROOT / "src" / "iconsdb" / "vhiconsdb.cpp"

ICON_NAME_RE = re.compile(r"^icon(\d{2})([A-Za-z0-9][A-Za-z0-9_-]*)\.svg$")


def collect_icons(icons_dir: Path) -> list[tuple[int, str, Path]]:
    """Собирает и проверяет иконки, возвращает список (номер, id, путь)."""
    icons: list[tuple[int, str, Path]] = []
    seen_numbers: dict[int, str] = {}
    seen_ids: dict[str, str] = {}

    for path in sorted(icons_dir.glob("*.svg")):
        match = ICON_NAME_RE.match(path.name)
        if not match:
            raise SystemExit(
                f"Ошибка: файл '{path.name}' не соответствует шаблону "
                "icon<XX><name>.svg"
            )

        number = int(match.group(1))
        icon_id = match.group(2)

        if number in seen_numbers:
            raise SystemExit(
                f"Ошибка: номер {number:02d} повторяется у файлов "
                f"'{seen_numbers[number]}' и '{path.name}'"
            )
        if icon_id in seen_ids:
            raise SystemExit(
                f"Ошибка: id '{icon_id}' повторяется у файлов "
                f"'{seen_ids[icon_id]}' и '{path.name}'"
            )

        seen_numbers[number] = path.name
        seen_ids[icon_id] = path.name
        icons.append((number, icon_id, path))

    icons.sort(key=lambda item: (item[0], item[1]))
    return icons


def format_bytes(data: bytes) -> str:
    """Форматирует байты в hex-строку C++-массива (12 байт в строке)."""
    lines = []
    for offset in range(0, len(data), 12):
        chunk = data[offset : offset + 12]
        lines.append("    " + ", ".join(f"0x{byte:02x}" for byte in chunk))
    return ",\n".join(lines)


def generate_cpp(icons: list[tuple[int, str, Path]], source_dir: str) -> str:
    """Формирует текст сгенерированного vhiconsdb.cpp."""
    parts: list[str] = []
    parts.append(
        "/**\n"
        " * @file vhiconsdb.cpp\n"
        " * @brief База встроенных SVG-иконок приложения.\n"
        " * @details Файл сгенерирован автоматически скриптом\n"
        " *          scripts/generate_icons.py. Не редактируйте вручную —\n"
        " *          изменения будут перезаписаны при следующем запуске.\n"
        " */\n"
    )
    parts.append(
        "#include \"vhiconsdb.hpp\"\n\n"
        "#include <QIcon>\n"
        "#include <QPixmap>\n\n"
        "#include <cstring>\n\n"
    )

    parts.append("namespace\n{\n")
    for index, (_number, icon_id, path) in enumerate(icons, start=1):
        data = path.read_bytes()
        parts.append(
            f"\n// {source_dir}/{path.name}\n"
            f"// id: {icon_id}\n"
            f"const std::uint8_t kIconData_{index:02d}[] = {{\n"
            f"{format_bytes(data)}\n"
            "};\n"
        )
    parts.append("\n} // namespace\n")

    parts.append(
        "\nconst VHIconsDB::IconRecord VHIconsDB::s_icons[] = {\n"
    )
    for index, (_number, icon_id, _path) in enumerate(icons, start=1):
        parts.append(
            f"    {{\"{icon_id}\", kIconData_{index:02d}, "
            f"sizeof(kIconData_{index:02d})}},\n"
        )
    parts.append(
        "};\n\n"
        "const std::size_t VHIconsDB::s_iconCount =\n"
        "    sizeof(VHIconsDB::s_icons) / sizeof(VHIconsDB::s_icons[0]);\n"
    )

    parts.append(
        "\n/**\n"
        " * @brief Ищет запись иконки по id.\n"
        " * @param id Идентификатор иконки.\n"
        " * @return Указатель на запись или nullptr, если id не найден.\n"
        " */\n"
        "const VHIconsDB::IconRecord * VHIconsDB::Find(const char *id)\n"
        "{\n"
        "    if (!id)\n"
        "        return nullptr;\n"
        "\n"
        "    for (std::size_t i = 0; i < s_iconCount; ++i)\n"
        "    {\n"
        "        if (std::strcmp(s_icons[i].id, id) == 0)\n"
        "            return &s_icons[i];\n"
        "    }\n"
        "    return nullptr;\n"
        "}\n"
        "\n"
        "/**\n"
        " * @brief Проверяет наличие иконки с указанным id.\n"
        " * @param id Идентификатор иконки.\n"
        " * @return true, если иконка найдена.\n"
        " */\n"
        "bool VHIconsDB::HasIcon(const char *id)\n"
        "{\n"
        "    return Find(id) != nullptr;\n"
        "}\n"
        "\n"
        "/**\n"
        " * @brief Возвращает SVG-данные иконки по её id.\n"
        " * @param id Идентификатор иконки.\n"
        " * @param size Размер данных в байтах (0, если не найдено).\n"
        " * @return Указатель на данные SVG или nullptr.\n"
        " */\n"
        "const std::uint8_t * VHIconsDB::GetSvgData(const char *id, std::size_t &size)\n"
        "{\n"
        "    const IconRecord *record = Find(id);\n"
        "    if (!record)\n"
        "    {\n"
        "        size = 0;\n"
        "        return nullptr;\n"
        "    }\n"
        "    size = record->size;\n"
        "    return record->data;\n"
        "}\n"
        "\n"
        "/**\n"
        " * @brief Возвращает иконку по её id.\n"
        " * @param id Идентификатор иконки.\n"
        " * @return QIcon; пустая иконка, если id не найден или SVG не загрузился.\n"
        " */\n"
        "QIcon VHIconsDB::GetIcon(const char *id)\n"
        "{\n"
        "    std::size_t size = 0;\n"
        "    const std::uint8_t *data = GetSvgData(id, size);\n"
        "    if (!data || size == 0)\n"
        "        return QIcon();\n"
        "\n"
        "    QPixmap pixmap;\n"
        "    if (!pixmap.loadFromData(data, static_cast<int>(size), \"SVG\"))\n"
        "        return QIcon();\n"
        "\n"
        "    return QIcon(pixmap);\n"
        "}\n"
    )

    return "".join(parts)


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Пакует SVG-иконки из папки icons в src/iconsdb/vhiconsdb.cpp"
    )
    parser.add_argument(
        "--icons-dir",
        type=Path,
        default=DEFAULT_ICONS_DIR,
        help=f"Папка с иконками (по умолчанию: {DEFAULT_ICONS_DIR})",
    )
    parser.add_argument(
        "--output",
        type=Path,
        default=DEFAULT_OUTPUT,
        help=f"Выходной .cpp файл (по умолчанию: {DEFAULT_OUTPUT})",
    )
    args = parser.parse_args()

    icons_dir = args.icons_dir.resolve()
    output = args.output.resolve()

    if not icons_dir.is_dir():
        raise SystemExit(f"Ошибка: папка не найдена: {icons_dir}")

    icons = collect_icons(icons_dir)
    if not icons:
        raise SystemExit(f"Ошибка: в папке нет SVG-иконок: {icons_dir}")

    try:
        source_dir = icons_dir.relative_to(ROOT).as_posix()
    except ValueError:
        source_dir = str(icons_dir)

    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text(generate_cpp(icons, source_dir), encoding="utf-8")

    print(f"Сгенерирован {output} ({len(icons)} иконок):")
    for number, icon_id, path in icons:
        print(f"  {number:02d}  {icon_id:<16} {path.name}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
