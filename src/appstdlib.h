#ifndef APPSTDLIB_H
#define APPSTDLIB_H

#include <SDL3/SDL_init.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_timer.h>

static const SDL_FColor RGBA_BLACK = {0, 0, 0, 1};
static const SDL_FColor RGBA_RED = {1, 0, 0, 1};
static const SDL_FColor RGBA_GREEN = {0, 1, 0, 1};

#define DEFAULT_TPF  SDL_MS_PER_SECOND / 60

#define SET_RENDER_COLOR_RGBA(renderer, color)                                 \
    SDL_SetRenderDrawColorFloat(renderer, color.r, color.g, color.b, color.a)

typedef struct Clock {
    Uint64 last_ticks;
    Uint32 tpf;
} Clock;

#endif
