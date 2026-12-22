#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include "asteroid.h"
#include "game_logic.h"
#include "projectile.h"

static const int SEED = 42;
static const float DELTA = 0.016;

static void test_new_ship_is_vulnerable(void) {
    spaceship *ship = create_default_spaceship(400, 300, 10);
    assert(ship->invincibility_frames == 0);
    assert(ship->health == 3);
    free_spaceship(ship);
}

//Asserts that a collision asteroid->ship hurts one life to the ship
static void test_collision_cost_one_life(void){
    game_state *game = init_game_logic(SEED);
    int hp = game->ship->health;

    game->asteroids.asteroids[0] = create_random_asteroid(game->ship->coord_x, game->ship->coord_y, 0.0, 0.0);
    game->asteroids.asteroid_num ++;

    update_game_logic(game, DELTA);

    assert(game->ship->health == hp-1);
    assert(game->ship->invincibility_frames > 0);

    free_game_logic(game);
}

//Asserts that a spaceship that has been hit doesn't lose one life each frame -> invicibility is working
static void test_invincibility_frames(void){
    game_state *game = init_game_logic(SEED);
    int hp = game->ship->health;

    game->asteroids.asteroids[0] = create_random_asteroid(game->ship->coord_x, game->ship->coord_y, 0.0, 0.0);
    game->asteroids.asteroid_num ++;

    update_game_logic(game, DELTA);
    update_game_logic(game, DELTA);

    assert(game->ship->health == hp-1);
    assert(game->ship->invincibility_frames > 0);

    free_game_logic(game);
}

//Asserts that the game logic stops when health is under or equal to 0
static void test_health_under_zero(void){
    game_state *game = init_game_logic(SEED);

    game->ship->health = 0;
    assert(update_game_logic(game, DELTA) == -1);

    game->ship->health = -1;
    assert(update_game_logic(game, DELTA) == -1);

    free_game_logic(game);
}

//Asserts that destroying an asteroid gives points
static void test_asteroid_destruction_gives_points(void){
    game_state *game = init_game_logic(SEED);

    game->asteroids.asteroids[0] = create_random_asteroid(0.0, 0.0, 0.0, 0.0);
    game->asteroids.asteroid_num = 1;

    game->projectiles.projectiles[0] = create_projectile(game->ship, 0.0);
    game->projectiles.projectiles[0].coord_x = 0.0;
    game->projectiles.projectiles[0].coord_y = 0.0;
    game->projectiles.num_projectiles = 1;

    assert(game->projectiles.num_projectiles == 1);
    assert(game->asteroids.asteroid_num == 1);

    update_game_logic(game, DELTA);

    assert(game->projectiles.num_projectiles == 0);
    assert(game->score == 1);

    free_game_logic(game);
}

//Asserts that there is no one projectile every frame -> projectile cooldown is working
static void test_projectile_cooldown(void){
    game_state *game = init_game_logic(SEED);
    game->input->key_shoot = true;
    update_game_logic(game, DELTA);
    update_game_logic(game, DELTA);
    assert(game->projectiles.num_projectiles == 1);
    free_game_logic(game);
}

int main(void) {
    test_new_ship_is_vulnerable();
    test_collision_cost_one_life();
    test_invincibility_frames();
    test_health_under_zero();
    test_asteroid_destruction_gives_points();
    test_projectile_cooldown();
    puts("All tests OK");
    return 0;
}
