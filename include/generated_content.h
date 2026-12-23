#ifndef GENERATED_CONTENT_H
#define GENERATED_CONTENT_H

#include "game_data.h"

#define GENERATED_CHARACTER_COUNT 3
#define GENERATED_UPGRADE_COUNT 5

static const CharacterDef GENERATED_CHARACTERS[GENERATED_CHARACTER_COUNT] = {
    { "bonk_knight", "Bonk Knight", 120, 1.6500f, 18, 1.4000f, 1, 0x7E89, 1 },
    { "spark_runner", "Spark Runner", 85, 2.2500f, 13, 2.2000f, 1, 0x335F, 2 },
    { "heavy_troll", "Heavy Smasher", 170, 1.2500f, 28, 0.9500f, 2, 0x351D, 3 },
};

static const UpgradeDef GENERATED_UPGRADES[GENERATED_UPGRADE_COUNT] = {
    { "swift_boots", "Botas Velices", "+15% velocidad de movimiento", STAT_MOVE_SPEED, 0.0000f, 0.1500f, RARITY_COMMON, 5 },
    { "heavy_impact", "Impacto Pesado", "+6 dano base por golpe", STAT_DAMAGE, 6.0000f, 0.0000f, RARITY_COMMON, 8 },
    { "rapid_trigger", "Cadencia Frenetica", "+20% velocidad de ataque", STAT_FIRE_RATE, 0.0000f, 0.2000f, RARITY_RARE, 5 },
    { "extra_bonk", "Proyectil Extra", "+1 proyectil o golpe adicional", STAT_PROJECTILE_COUNT, 1.0000f, 0.0000f, RARITY_EPIC, 3 },
    { "vital_core", "Nucleo Vital", "+25 HP maximo y cura 25 HP", STAT_MAX_HP, 25.0000f, 0.0000f, RARITY_COMMON, 6 },
};

#endif // GENERATED_CONTENT_H
