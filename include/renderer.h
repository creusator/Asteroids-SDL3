#ifndef RENDERER_H
#define RENDERER_H

#include <SDL3/SDL.h>
#include "asteroid.h"
#include "projectile.h"

void display_polygon(SDL_Renderer *renderer, float coord_x, float coord_y, float* points, int point_num);

void display_asteroid_array(SDL_Renderer *renderer, asteroid_array *array);

void display_projectile_array(projectile_array *array, SDL_Renderer *renderer);


#endif
