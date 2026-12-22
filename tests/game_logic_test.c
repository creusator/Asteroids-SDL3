#include <assert.h>
#include <stdio.h>
#include "asteroid.h"
#include "game_logic.h"
#include "projectile.h"
#include "constants.h"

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
    game->asteroids.asteroids[0].size = ASTEROID_SMALL;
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

//Asserts that destroying a large asteroid makes two smaller ones
static void test_asteroid_divison(void){
    game_state *game = init_game_logic(SEED);

    game->asteroids.asteroids[0] = create_random_asteroid(0.0, 0.0, 0.0, 0.0);
    game->asteroids.asteroid_num = 1;
    game->asteroids.asteroids[0].size = ASTEROID_LARGE;

    game->projectiles.projectiles[0] = create_projectile(game->ship, 0.0);
    game->projectiles.projectiles[0].coord_x = 0.0;
    game->projectiles.projectiles[0].coord_y = 0.0;
    game->projectiles.num_projectiles = 1;

    assert(game->projectiles.num_projectiles == 1);
    assert(game->asteroids.asteroid_num == 1);

    update_game_logic(game, DELTA);

    assert(game->asteroids.asteroid_num == 2); //Original asteroid destroyed birthed two childs
    assert(game->asteroids.asteroids[0].size == ASTEROID_MEDIUM);
    assert(game->asteroids.asteroids[1].size == ASTEROID_MEDIUM);
    assert(game->projectiles.num_projectiles == 0);
    assert(game->score == 1);

    free_game_logic(game);
}

//Asserts that no asteroid can be added when array is full
static void test_asteroid_array_limits(void){
    game_state* game = init_game_logic(SEED);

    //Fills the asteroid array
    for (int i = 0; i < MAX_ASTEROIDS; i++)
        game->asteroids.asteroids[i] = create_random_asteroid(0.0, 0.0, 0.0, 0.0);
    game->asteroids.asteroid_num = MAX_ASTEROIDS;
    game->asteroid_tick = game->required_asteroid_tick; //Request new asteroid

    update_game_logic(game, DELTA);
    assert(game->asteroids.asteroid_num <= MAX_ASTEROIDS); //New asteroid didn't spawn due to array being full

    free_game_logic(game);
}

//Asserts that no projectile can be added when array is full
static void test_projectile_array_limits(void){
    game_state* game = init_game_logic(SEED);

    //Fills the projectile array
    for (int i = 0; i < MAX_PROJECTILES; i++)
        game->projectiles.projectiles[i] = create_projectile(game->ship, 0.0);
    game->projectiles.num_projectiles = MAX_PROJECTILES;
    game->projectile_tick = 30; //Request new projectile
    game->input->key_shoot = true;

    update_game_logic(game, DELTA);

    assert(game->projectiles.num_projectiles == MAX_PROJECTILES); //New projectile didn't spawn due to array being full

    free_game_logic(game);
}

//Asserts that two games using the same seed are strictly the same
static void test_seed_same_game(void){

    game_state *game1 = init_game_logic(SEED); //Set srand
    assert(game1->asteroids.asteroid_num == 0);
    for (int i = 0; i < 500; i++) {
        update_game_logic(game1, DELTA);
    }

    game_state *game2 = init_game_logic(SEED); //Reset srand
    assert(game2->asteroids.asteroid_num == 0);
    for (int i = 0; i < 500; i++){
        update_game_logic(game2, DELTA);
    }

    assert(game1->asteroids.asteroid_num == game2->asteroids.asteroid_num);
    for(int i=0; i<game1->asteroids.asteroid_num; i++){
        assert(game1->asteroids.asteroids[i].coord_x == game2->asteroids.asteroids[i].coord_x);
        assert(game1->asteroids.asteroids[i].coord_y == game2->asteroids.asteroids[i].coord_y);
        assert(game1->asteroids.asteroids[i].size == game2->asteroids.asteroids[i].size);
        assert(game1->asteroids.asteroids[i].vel_x == game2->asteroids.asteroids[i].vel_x);
        assert(game1->asteroids.asteroids[i].vel_y == game2->asteroids.asteroids[i].vel_y);
        assert(game1->ship->health == game2->ship->health);
        assert(game1->ship->coord_x == game2->ship->coord_x);
        assert(game1->ship->coord_y == game2->ship->coord_y);
        assert(game1->score == game2->score);
    }

    free_game_logic(game1);
    free_game_logic(game2);
}

int main(void) {
    test_new_ship_is_vulnerable();
    test_collision_cost_one_life();
    test_invincibility_frames();
    test_health_under_zero();
    test_asteroid_destruction_gives_points();
    test_projectile_cooldown();
    test_asteroid_divison();
    test_asteroid_array_limits();
    test_projectile_array_limits();
    test_seed_same_game();
    puts("All tests OK");
    return 0;
}
