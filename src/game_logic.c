#include "game_logic.h"
#include "asteroid.h"
#include "collision.h"
#include "constants.h"
#include "input.h"
#include "projectile.h"
#include <SDL3/SDL_iostream.h>
#include <stdint.h>
#include <stdlib.h>

game_state* init_game_logic(unsigned int seed){
    game_state *state = calloc(1, sizeof(game_state));
    state->elapsed_time = 0.0f;
    state->shoot_cooldown = 0.0; // déjà chargé pour tirer dès le début
    state->asteroid_spawn_timer = 1.0; //Wait n second before starting the spawn loop
    state->asteroid_spawn_interval = 1.0; //One asteroid per second
    state->min_asteroid_spawn_interval = 0.1; //Ten asteroid per second
    state->input = calloc(1, sizeof(input_state));
    state->ship = create_default_spaceship(WINDOW_WIDTH/2.0, WINDOW_HEIGHT/2.0, 10);
    state->asteroids.asteroid_num = 0;
    state->projectiles.num_projectiles = 0;
    state->score = 0;
    srand(seed);
    return state;
}

int update_game_logic(game_state* state, float dt){
    if (state->ship->health <= 0) {
        return -1; // TODO : Renvoyer vers l'écran de mort, peut être faudra il utiliser une fonction pour checker les conditions d'arrets du programme...
    }

    state->elapsed_time += dt;

    update_spaceship(state->ship, state->input->key_left, state->input->key_right, state->input->key_up, state->input->key_down, dt);
    collide_asteroid_array(&state->asteroids, state->ship);
    collide_projectile_array(&state->projectiles, &state->asteroids, &state->score);
    move_asteroid_array(&state->asteroids, dt);
    update_projectile_array(&state->projectiles, dt);
    wrap_asteroid_array(&state->asteroids);

    if (state->asteroid_spawn_timer <= 0.0) {
        state->asteroid_spawn_timer = state->asteroid_spawn_interval;
        if (state->asteroids.asteroid_num < MAX_ASTEROIDS) {
            float rx = rand() % WINDOW_WIDTH;
            float rvx = (((rand()%10)-5)*0.05)*60;
            float rvy = (((rand()%10)*0.05)+0.5)*60;
            state->asteroids.asteroids[state->asteroids.asteroid_num] = create_random_asteroid(rx, 0.0, rvx, rvy);
            state->asteroids.asteroid_num++;
        }
    }
    state->asteroid_spawn_timer -= dt;
    if (state->elapsed_time >= 15.0f) {
        state->asteroid_spawn_interval = state->asteroid_spawn_interval *0.5;
        if (state->asteroid_spawn_interval <= state->min_asteroid_spawn_interval){
            state->asteroid_spawn_interval = state->min_asteroid_spawn_interval;
        }
        state->elapsed_time = 0.0f;
    }
    state->shoot_cooldown -= dt;
    if (state->input->key_shoot && state->shoot_cooldown <= 0.0f && state->projectiles.num_projectiles < MAX_PROJECTILES) {
        state->shoot_cooldown = SHOOT_INTERVAL;
        state->projectiles.projectiles[state->projectiles.num_projectiles] = create_projectile(state->ship, PROJECTILE_SPEED);
        state->projectiles.num_projectiles++;
    }
    return 0;
}

void free_game_logic(game_state *state){
    free_spaceship(state->ship);
    free(state->input);
    free(state);
}
