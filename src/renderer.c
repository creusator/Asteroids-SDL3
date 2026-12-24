#include "renderer.h"

void display_polygon(SDL_Renderer *renderer, float coord_x, float coord_y, float* points, int point_num) {
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255); // blanc
    for (int i = 0; i < point_num/2; i++) {
        SDL_RenderLine(renderer, coord_x + points[(i*2) % (point_num)], //x1
                                 coord_y + points[(i*2+1) % (point_num)], //y1
                                 coord_x + points[(i*2+2) % (point_num)], //x2
                                 coord_y + points[(i*2+3) % (point_num)]); //y2
    }
}

void display_asteroid_array(SDL_Renderer *renderer, asteroid_array *array) {
    for (int i = 0; i < array->asteroid_num; i++) {
        display_polygon(renderer, array->asteroids[i].coord_x, array->asteroids[i].coord_y, array->asteroids[i].points, array->asteroids[i].point_num);
    }
}

void display_projectile_array(projectile_array *array, SDL_Renderer *renderer){
    for (int i = 0; i < array->num_projectiles; i++) {
        projectile proj = array->projectiles[i];
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255); //blanc
        SDL_RenderLine(renderer, proj.coord_x, proj.coord_y, proj.coord_x, proj.coord_y + proj.lenght);
    }
}
