#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game_data.h"
#include "generated_content.h"

// Nota: Cuando compiles con BlocksDS en la consola real o emulador,
// incluye <nds.h> y conecta el renderizado (consoleDemoInit / videoSetMode / 3D)
// y la entrada (scanKeys / keysDown / touchRead).
#ifdef __NDS__
#include <nds.h>
#endif

static void init_run_from_character(RunState *run, int char_idx) {
    if (char_idx < 0 || char_idx >= GENERATED_CHARACTER_COUNT) {
        char_idx = 0;
    }
    const CharacterDef *c = &GENERATED_CHARACTERS[char_idx];
    memset(run, 0, sizeof(*run));
    run->selected_character_idx = char_idx;
    run->max_hp = (float)c->max_hp;
    run->hp = (float)c->max_hp;
    run->move_speed = c->move_speed;
    run->damage = (float)c->base_damage;
    run->attacks_per_sec = c->attacks_per_sec;
    run->projectile_count = c->starting_projectiles;
    run->pickup_radius = 28;
    run->xp = 0;
    run->xp_to_next_level = 25;
    run->level = 1;
    run->wave = 1;
    run->wave_timer = 20.0f;
    run->kills = 0;
    run->in_levelup_menu = false;
}

static void apply_upgrade(RunState *run, int upgrade_idx) {
    if (upgrade_idx < 0 || upgrade_idx >= GENERATED_UPGRADE_COUNT) {
        return;
    }
    const UpgradeDef *u = &GENERATED_UPGRADES[upgrade_idx];
    int max_s = (u->max_stacks < 64) ? u->max_stacks : 64;
    if (run->upgrade_stacks[upgrade_idx] >= max_s) {
        return;
    }
    run->upgrade_stacks[upgrade_idx]++;

    switch (u->stat) {
        case STAT_MAX_HP:
            run->max_hp += u->add_value;
            run->hp += u->add_value;
            if (run->hp > run->max_hp) run->hp = run->max_hp;
            break;
        case STAT_MOVE_SPEED:
            run->move_speed = (run->move_speed + u->add_value) * (1.0f + u->mul_value);
            break;
        case STAT_DAMAGE:
            run->damage = (run->damage + u->add_value) * (1.0f + u->mul_value);
            break;
        case STAT_FIRE_RATE:
            run->attacks_per_sec = (run->attacks_per_sec + u->add_value) * (1.0f + u->mul_value);
            break;
        case STAT_PROJECTILE_COUNT:
            run->projectile_count = (uint8_t)(run->projectile_count + (int)u->add_value);
            break;
        case STAT_PICKUP_RADIUS:
            run->pickup_radius = (uint16_t)((run->pickup_radius + u->add_value) * (1.0f + u->mul_value));
            break;
    }
}

static void roll_levelup_choices(RunState *run) {
    run->in_levelup_menu = true;
    int count = GENERATED_UPGRADE_COUNT;
    for (int i = 0; i < MAX_UPGRADE_CHOICES; i++) {
        if (count > 0) {
            run->upgrade_choices[i] = (rand() + i) % count;
        } else {
            run->upgrade_choices[i] = -1;
        }
    }
}

static void step_simulation(RunState *run, float dt) {
    if (run->in_levelup_menu) {
        return;
    }

    run->wave_timer -= dt;
    if (run->wave_timer <= 0.0f) {
        run->wave++;
        run->wave_timer = 20.0f;
    }

    // Avance simulado de XP/oleadas para probar subida de nivel y mejoras
    run->xp += (uint32_t)(5.0f * dt * 10.0f);
    if (run->xp >= run->xp_to_next_level) {
        run->xp -= run->xp_to_next_level;
        run->level++;
        run->xp_to_next_level = (uint32_t)(run->xp_to_next_level * 1.25f) + 10;
        roll_levelup_choices(run);
    }
}

static void print_hud_snapshot(const RunState *run) {
    const CharacterDef *c = &GENERATED_CHARACTERS[run->selected_character_idx];
    printf("Personaje: %s (Mesh %u) | HP: %.0f/%.0f | DMG: %.1f | Vel: %.2f | Proy: %u\n",
           c->name, c->mesh_preset_id, run->hp, run->max_hp, run->damage, run->move_speed, run->projectile_count);
    printf("Oleada: %u | Nivel: %u | XP: %u/%u | Bajas: %u\n",
           run->wave, run->level, run->xp, run->xp_to_next_level, run->kills);
}

int main(void) {
    srand(1337);

#ifdef __NDS__
    consoleDemoInit();
    printf("NDS Megabonk Starter\n");
#endif

    RunState run;
    init_run_from_character(&run, 0);
    print_hud_snapshot(&run);

    // Simula unos pasos hasta activar una seleccion de upgrade
    for (int step = 0; step < 12 && !run.in_levelup_menu; step++) {
        step_simulation(&run, 0.5f);
    }

    if (run.in_levelup_menu && run.upgrade_choices[0] >= 0) {
        int chosen = run.upgrade_choices[0];
        printf("Aplicando upgrade: %s\n", GENERATED_UPGRADES[chosen].name);
        apply_upgrade(&run, chosen);
        run.in_levelup_menu = false;
        print_hud_snapshot(&run);
    }

#ifdef __NDS__
    while (1) {
        swiWaitForVBlank();
    }
#endif

    return 0;
}
