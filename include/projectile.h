#ifndef PROJECTILE_H
#define PROJECTILE_H

#include "spaceship.h"
#include "constants.h"

typedef struct {
    float coord_x;
    float coord_y;
    float speed;
    int lenght;
} projectile;

typedef struct {
    projectile projectiles[MAX_PROJECTILES];
    int num_projectiles; //taille_effective
} projectile_array;

projectile create_projectile(spaceship *ship, float speed);

void update_projectile_array(projectile_array *array, float dt);

void destroy_projectile(projectile_array *array, int index);

#endif
