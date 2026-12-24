#ifndef __GAME_LOGIC_H__
#define __GAME_LOGIC_H__

#include "asteroid.h"
#include "input.h"
#include "projectile.h"
#include "spaceship.h"
#include <stdint.h>

typedef struct {
    spaceship* ship;

    asteroid_array asteroids;
    float asteroid_spawn_timer;
    float asteroid_spawn_interval;
    float min_asteroid_spawn_interval;
    input_state* input;
    float shoot_cooldown;
    projectile_array projectiles;

    int score;

    uint64_t last_tick;
    float elapsed_time;
} game_state;

game_state* init_game_logic(unsigned int seed);

int update_game_logic(game_state* state, float dt);

void free_game_logic(game_state* state);

#endif
