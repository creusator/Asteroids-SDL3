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
    int asteroid_tick;
    float required_asteroid_tick;
    float min_asteroid_tick;
    input_state* input;
    int projectile_tick;
    projectile_array projectiles;

    int score;

    uint64_t last_tick;
    float elapsed_time;
} game_state;

game_state* init_game_logic(unsigned int seed);

int update_game_logic(game_state* state, float dt);

void free_game_logic(game_state* state);

#endif
