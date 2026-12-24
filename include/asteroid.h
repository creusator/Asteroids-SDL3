#ifndef ASTEROID_H
#define ASTEROID_H

#include "constants.h"

#define MAX_ASTEROID_POINTS 20

typedef enum {
    ASTEROID_LARGE,
    ASTEROID_MEDIUM,
    ASTEROID_SMALL
} asteroid_size;

typedef struct {
    float coord_x, coord_y;
    float vel_x, vel_y;
    float points[MAX_ASTEROID_POINTS];
    int point_num; //taille effective
    int width; //taille collision
    asteroid_size size;
} asteroid;

typedef struct{
    asteroid asteroids[MAX_ASTEROIDS];
    int asteroid_num; //taille effective
} asteroid_array;

asteroid create_asteroid(float x, float y, float vel_x, float vel_y, asteroid_size size);

asteroid create_random_asteroid(float x, float y, float vel_x, float vel_y);

void move_asteroid(asteroid *asteroid, float dt);

void move_asteroid_array(asteroid_array *array, float dt);

void wrap_asteroid(asteroid *asteroid);

void wrap_asteroid_array(asteroid_array *array);

void destroy_asteroid(asteroid_array *array, int index);

#endif
