#include "projectile.h"

projectile create_projectile(spaceship *ship, float speed){
    projectile proj;
    proj.coord_x = ship->coord_x;
    proj.coord_y = ship->coord_y-30;
    proj.speed = speed;
    proj.lenght = 20;
    return proj;
}

void update_projectile_array(projectile_array *array, float dt){
    for (int i = 0; i < array->num_projectiles; i++) {
        projectile proj = array->projectiles[i];
        if (proj.coord_y < 0) {
            destroy_projectile(array, i);
            i--;
        } else {
            proj.coord_y -= proj.speed * dt;
            array->projectiles[i] = proj;
        }
    }
}

void destroy_projectile(projectile_array *array, int index) {
    array->projectiles[index] = array->projectiles[array->num_projectiles - 1];
    array->num_projectiles--;
}
