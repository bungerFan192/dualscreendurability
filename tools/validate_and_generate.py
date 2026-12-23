#!/usr/bin/env python3
import argparse
import glob
import json
import os
import sys

ROOT_DIR = os.path.abspath(os.path.join(os.path.dirname(__file__), ".."))
CHAR_DIR = os.path.join(ROOT_DIR, "data", "characters")
UPG_DIR = os.path.join(ROOT_DIR, "data", "upgrades")
OUT_HEADER = os.path.join(ROOT_DIR, "include", "generated_content.h")

VALID_STATS = {
    "STAT_MAX_HP",
    "STAT_MOVE_SPEED",
    "STAT_DAMAGE",
    "STAT_FIRE_RATE",
    "STAT_PROJECTILE_COUNT",
    "STAT_PICKUP_RADIUS",
}

VALID_RARITIES = {
    "RARITY_COMMON",
    "RARITY_RARE",
    "RARITY_EPIC",
}


def c_escape(text: str) -> str:
    return text.replace("\\", "\\\\").replace('"', '\\"')


def hex_to_rgb555(hex_color: str) -> int:
    clean = hex_color.strip().lstrip("#")
    if len(clean) != 6:
        raise ValueError(f"Color hexadecimal invalido: '{hex_color}' (esperado #RRGGBB)")
    r = int(clean[0:2], 16) >> 3
    g = int(clean[2:4], 16) >> 3
    b = int(clean[4:6], 16) >> 3
    return (b << 10) | (g << 5) | r


def load_characters():
    files = sorted(glob.glob(os.path.join(CHAR_DIR, "*.json")))
    characters = []
    for path in files:
        with open(path, "r", encoding="utf-8") as f:
            payload = json.load(f)
        if "characters" not in payload or not isinstance(payload["characters"], list):
            raise ValueError(f"{path} debe contener una lista 'characters'")
        for c in payload["characters"]:
            for req in ("id", "name", "max_hp", "move_speed", "base_damage", "attacks_per_sec", "starting_projectiles", "color_hex", "mesh_preset_id"):
                if req not in c:
                    raise ValueError(f"Falta el campo '{req}' en personaje de {path}")
            if c["max_hp"] <= 0:
                raise ValueError(f"max_hp debe ser > 0 en '{c['id']}'")
            if c["move_speed"] <= 0:
                raise ValueError(f"move_speed debe ser > 0 en '{c['id']}'")
            rgb555 = hex_to_rgb555(c["color_hex"])
            characters.append({
                "id": str(c["id"])[:23],
                "name": str(c["name"])[:23],
                "max_hp": int(c["max_hp"]),
                "move_speed": float(c["move_speed"]),
                "base_damage": int(c["base_damage"]),
                "attacks_per_sec": float(c["attacks_per_sec"]),
                "starting_projectiles": max(1, int(c["starting_projectiles"])),
                "rgb555": rgb555,
                "mesh_preset_id": int(c["mesh_preset_id"]),
            })
    if not characters:
        raise ValueError("No se encontraron personajes validos en data/characters/")
    return characters


def load_upgrades():
    files = sorted(glob.glob(os.path.join(UPG_DIR, "*.json")))
    upgrades = []
    for path in files:
        with open(path, "r", encoding="utf-8") as f:
            payload = json.load(f)
        if "upgrades" not in payload or not isinstance(payload["upgrades"], list):
            raise ValueError(f"{path} debe contener una lista 'upgrades'")
        for u in payload["upgrades"]:
            for req in ("id", "name", "description", "stat", "add_value", "mul_value", "rarity", "max_stacks"):
                if req not in u:
                    raise ValueError(f"Falta el campo '{req}' en upgrade de {path}")
            if u["stat"] not in VALID_STATS:
                raise ValueError(f"Stat invalido '{u['stat']}' en upgrade '{u['id']}'")
            if u["rarity"] not in VALID_RARITIES:
                raise ValueError(f"Rarity invalida '{u['rarity']}' en upgrade '{u['id']}'")
            if int(u["max_stacks"]) < 1:
                raise ValueError(f"max_stacks debe ser >= 1 en '{u['id']}'")
            upgrades.append({
                "id": str(u["id"])[:23],
                "name": str(u["name"])[:23],
                "description": str(u["description"])[:63],
                "stat": u["stat"],
                "add_value": float(u["add_value"]),
                "mul_value": float(u["mul_value"]),
                "rarity": u["rarity"],
                "max_stacks": int(u["max_stacks"]),
            })
    if not upgrades:
        raise ValueError("No se encontraron upgrades validos en data/upgrades/")
    return upgrades


def generate_header(characters, upgrades):
    lines = [
        "#ifndef GENERATED_CONTENT_H",
        "#define GENERATED_CONTENT_H",
        "",
        '#include "game_data.h"',
        "",
        f"#define GENERATED_CHARACTER_COUNT {len(characters)}",
        f"#define GENERATED_UPGRADE_COUNT {len(upgrades)}",
        "",
        "static const CharacterDef GENERATED_CHARACTERS[GENERATED_CHARACTER_COUNT] = {",
    ]
    for c in characters:
        lines.append(
            f'    {{ "{c_escape(c["id"])}", "{c_escape(c["name"])}", '
            f'{c["max_hp"]}, {c["move_speed"]:.4f}f, {c["base_damage"]}, '
            f'{c["attacks_per_sec"]:.4f}f, {c["starting_projectiles"]}, '
            f'0x{c["rgb555"]:04X}, {c["mesh_preset_id"]} }},'
        )
    lines.extend([
        "};",
        "",
        "static const UpgradeDef GENERATED_UPGRADES[GENERATED_UPGRADE_COUNT] = {",
    ])
    for u in upgrades:
        lines.append(
            f'    {{ "{c_escape(u["id"])}", "{c_escape(u["name"])}", '
            f'"{c_escape(u["description"])}", {u["stat"]}, '
            f'{u["add_value"]:.4f}f, {u["mul_value"]:.4f}f, '
            f'{u["rarity"]}, {u["max_stacks"]} }},'
        )
    lines.extend([
        "};",
        "",
        "#endif // GENERATED_CONTENT_H",
        "",
    ])
    os.makedirs(os.path.dirname(OUT_HEADER), exist_ok=True)
    with open(OUT_HEADER, "w", encoding="utf-8") as f:
        f.write("\n".join(lines))


def main():
    parser = argparse.ArgumentParser(description="Valida datos JSON y genera cabecera C para NDS.")
    parser.add_argument("--check-only", action="store_true", help="Solo valida sin escribir el archivo .h")
    args = parser.parse_args()

    try:
        characters = load_characters()
        upgrades = load_upgrades()
        if not args.check_only:
            generate_header(characters, upgrades)
            print(f"OK: {len(characters)} personajes y {len(upgrades)} upgrades -> {OUT_HEADER}")
        else:
            print(f"OK: {len(characters)} personajes y {len(upgrades)} upgrades validados.")
    except Exception as exc:
        print(f"ERROR de validacion: {exc}", file=sys.stderr)
        sys.exit(1)


if __name__ == "__main__":
    main()
