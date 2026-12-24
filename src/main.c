#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_ttf/SDL_ttf.h>

#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

#include "constants.h"
#include "renderer.h"
#include "spaceship.h"
#include "user_interface.h"
#include "game_logic.h"

typedef struct {
    SDL_Window *window;
    SDL_Renderer *renderer;
    TTF_TextEngine *engine;
    TTF_Font *font;
    TTF_Text *score_label;
    TTF_Text *score_value;
    TTF_Text *health_label;
    TTF_Text *health_value;
    Uint64 last_tick;
    game_state* game_state;
} app_state;

/* This function runs once at startup. */
SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[]){
    app_state* app = calloc(1, sizeof(*app));
    app->last_tick = SDL_GetTicks();
    app->game_state = init_game_logic(time(NULL));
    *appstate = app;
    (void)argc;
    (void)argv;

    /* Create the window */
    if (!SDL_CreateWindowAndRenderer(WINDOW_TITLE, WINDOW_WIDTH, WINDOW_HEIGHT, 0, &app->window, &app->renderer)) {
        SDL_Log("Couldn't create window and renderer: %s\n", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    SDL_SetRenderVSync(app->renderer, 1);

    if (!TTF_Init()) {
        SDL_Log("Couldn't initialize SDL_ttf: %s\n", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    /* Load the font */
    app->font = TTF_OpenFont("fonts/SpaceGrotesk-Medium.ttf", 24);
    if (!app->font) {
        SDL_Log("Couldn't open font: %s\n", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    /* Create the text engine */
    app->engine = TTF_CreateRendererTextEngine(app->renderer);
    if (!app->engine) {
        SDL_Log("Couldn't create text engine: %s\n", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    /* Create the texts */
    app->score_label = TTF_CreateText(app->engine, app->font, "Score: ", 0);
    TTF_SetTextColor(app->score_label, 255, 255, 255, 255); // White
    app->score_value = TTF_CreateText(app->engine, app->font, "0", 0);
    TTF_SetTextColor(app->score_value, 255, 255, 255, 255); // White
    app->health_label = TTF_CreateText(app->engine, app->font, "Health: ", 0);
    TTF_SetTextColor(app->health_label, 255, 255, 255, 255); // White
    app->health_value = TTF_CreateText(app->engine, app->font, "0", 0);
    TTF_SetTextColor(app->health_value, 255, 255, 255, 255); // White

    return SDL_APP_CONTINUE;
}

/* This function runs when a new event (mouse input, keypresses, etc) occurs. */
SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event){
    app_state* app = appstate;
    if (event->type == SDL_EVENT_QUIT){
        return SDL_APP_SUCCESS;
    }
    if (event->type == SDL_EVENT_KEY_DOWN) {
        if (event->key.key == SDLK_ESCAPE)
            return SDL_APP_SUCCESS;
        if (event->key.key == SDLK_Q){
            app->game_state->input->key_left = true;
        }
        if (event->key.key == SDLK_D){
            app->game_state->input->key_right = true;
        }
        if (event->key.key == SDLK_Z){
            app->game_state->input->key_up = true;
        }
        if (event->key.key == SDLK_S){
            app->game_state->input->key_down = true;
        }
        if (event->key.key == SDLK_SPACE){
            app->game_state->input->key_shoot = true;
        }
    }
    if (event->type == SDL_EVENT_KEY_UP) {
        if (event->key.key == SDLK_Q){
            app->game_state->input->key_left = false;
        }
        if (event->key.key == SDLK_D){
            app->game_state->input->key_right = false;
        }
        if (event->key.key == SDLK_Z){
            app->game_state->input->key_up = false;
        }
        if (event->key.key == SDLK_S){
            app->game_state->input->key_down = false;
        }
        if (event->key.key == SDLK_SPACE){
            app->game_state->input->key_shoot = false;
        }
    }
    return SDL_APP_CONTINUE;
}

/* This function runs once per frame, and is the heart of the program. */
SDL_AppResult SDL_AppIterate(void *appstate) {
    app_state* app = appstate;

    Uint64 now = SDL_GetTicks();
    float dt = (now - app->last_tick) / 1000.0f;

    update_game_logic(app->game_state, dt);

    // --- Rendu ---
    SDL_SetRenderDrawColor(app->renderer, 0, 0, 0, 255); // noir
    SDL_RenderClear(app->renderer);
    display_asteroid_array(app->renderer, &app->game_state->asteroids);
    display_projectile_array(&app->game_state->projectiles, app->renderer);
    if (app->game_state->ship->invincibility_frames % 10 < 5){
        display_polygon(app->renderer, app->game_state->ship->coord_x, app->game_state->ship->coord_y, app->game_state->ship->points, app->game_state->ship->point_num);
    }
    update_ui(app->renderer, app->game_state->ship, app->game_state->score, app->score_value, app->health_value);

    /* Draw the text */
    TTF_DrawRendererText(app->score_label, WINDOW_WIDTH/10.0, WINDOW_HEIGHT - WINDOW_HEIGHT/10.0);
    TTF_DrawRendererText(app->score_value, WINDOW_WIDTH/4.0, WINDOW_HEIGHT - WINDOW_HEIGHT/10.0);
    TTF_DrawRendererText(app->health_label, WINDOW_WIDTH - 200.0f, WINDOW_HEIGHT - WINDOW_HEIGHT/10.0);
    TTF_DrawRendererText(app->health_value, WINDOW_WIDTH - 100.0f, WINDOW_HEIGHT - WINDOW_HEIGHT/10.0);

    SDL_RenderPresent(app->renderer);
    app->last_tick = now;
    return SDL_APP_CONTINUE;
}

/* This function runs once at shutdown. */
void SDL_AppQuit(void *appstate, SDL_AppResult result) {
    app_state* app = appstate;
    (void)result;
    TTF_DestroyText(app->score_label);
    TTF_DestroyText(app->score_value);
    TTF_DestroyText(app->health_label);
    TTF_DestroyText(app->health_value);
    TTF_DestroyRendererTextEngine(app->engine);
    TTF_CloseFont(app->font);
    SDL_DestroyRenderer(app->renderer);
    SDL_DestroyWindow(app->window);
    free_game_logic(app->game_state);
    free(app);
    TTF_Quit();
    SDL_Quit();
}
