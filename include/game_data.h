#ifndef GAME_DATA_H
#define GAME_DATA_H

#include <stdint.h>
#include <stdbool.h>

#define MAX_NAME_LEN 24
#define MAX_DESC_LEN 64
#define MAX_UPGRADE_CHOICES 3

typedef enum {
    STAT_MAX_HP = 0,
    STAT_MOVE_SPEED,
    STAT_DAMAGE,
    STAT_FIRE_RATE,
    STAT_PROJECTILE_COUNT,
    STAT_PICKUP_RADIUS
} StatType;

typedef enum {
    RARITY_COMMON = 0,
    RARITY_RARE,
    RARITY_EPIC
} UpgradeRarity;

typedef struct {
    char id[MAX_NAME_LEN];
    char name[MAX_NAME_LEN];
    uint16_t max_hp;
    float move_speed;
    uint16_t base_damage;
    float attacks_per_sec;
    uint8_t starting_projectiles;
    uint16_t color_rgb555; // Formato RGB555 útil para DS (15 bits)
    uint8_t mesh_preset_id;
} CharacterDef;

typedef struct {
    char id[MAX_NAME_LEN];
    char name[MAX_NAME_LEN];
    char description[MAX_DESC_LEN];
    StatType stat;
    float add_value;
    float mul_value;
    UpgradeRarity rarity;
    uint8_t max_stacks;
} UpgradeDef;

typedef struct {
    int selected_character_idx;
    float hp;
    float max_hp;
    float move_speed;
    float damage;
    float attacks_per_sec;
    uint8_t projectile_count;
    uint16_t pickup_radius;
    uint32_t xp;
    uint32_t xp_to_next_level;
    uint16_t level;
    uint16_t wave;
    float wave_timer;
    uint32_t kills;
    bool in_levelup_menu;
    int upgrade_choices[MAX_UPGRADE_CHOICES];
    int upgrade_stacks[64];
} RunState;

#endif // GAME_DATA_H
