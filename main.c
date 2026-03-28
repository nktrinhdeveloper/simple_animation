#include <SDL3/SDL_main.h>
#include <puppet.h>

typedef struct App {
    SDL_Window *window;
    SDL_Renderer *renderer;
    Clock clock;
    Puppet puppet;
    bool is_running;
} App;

static App *create_app(const Uint32 w, const Uint32 h);
static void destroy_app(App **app);
static void mainloop(App *app);
static void event_listening(App *app);
static void render(App *app);
static bool update(App *app);
static void app_ticking(Clock *app_clock);

int main(int argc, char **argv) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("failed to init sdl\nError: %s\n", SDL_GetError());
        return -1;
    }

    App *app = create_app(640, 640);
    mainloop(app);
    destroy_app(&app);

    SDL_Quit();
    return 0;
}

App *create_app(const Uint32 w, const Uint32 h) {
    App *app = SDL_malloc(sizeof(App));
    SDL_memset(app, 0, sizeof(App));
    if (!SDL_CreateWindowAndRenderer("Basic", w, h, 0,
                                     &app->window, &app->renderer)) {
        SDL_Log("failed to create window and renderer\nError: %s\n", SDL_GetError());
        SDL_free(app);
        return NULL;
    }

    SDL_FRect puppet_dst = {.x = (w / 2.f) - 50, (h / 2.f) - 200, 100, 400};
    SDL_memset(&app->clock, 0, sizeof(Clock));
    init_default_puppet(&app->puppet, &puppet_dst);
    // app->pup = create_default_puppet(&puppet_dst);
    app->is_running = true;
    return app;
}

void destroy_app(App **app) {
    if(!app || !*app)
        return;
    clear_puppet(&(*app)->puppet);
    SDL_DestroyRenderer((*app)->renderer);
    SDL_DestroyWindow((*app)->window);
    // destroy_puppet(&(*app)->pup);
    SDL_free(*app);
    *app = NULL;
}

void mainloop(App *app) {
    while (app->is_running) {
        event_listening(app);

        if (update(app))
            render(app);

        app_ticking(&app->clock);
    }
}

void event_listening(App *app) {
    SDL_Event evt;
    while (SDL_PollEvent(&evt)) {
        switch (evt.type) {
            case SDL_EVENT_QUIT:
                app->is_running = false;
                break;
            case SDL_EVENT_KEY_UP:
                if (evt.key.key == SDLK_ESCAPE)
                    app->is_running = false;
                break;
        }
    }
}

void render(App *app) {
    SET_RENDER_COLOR_RGBA(app->renderer, RGBA_BLACK);
    SDL_RenderClear(app->renderer);
    
    render_puppet(app->renderer, &app->puppet);

    SDL_RenderPresent(app->renderer);
}

bool update(App *app) {
    static Uint32 first = 0;
    return first++ == 0;
}

void app_ticking(Clock *app_clock) {
    Uint64 now = SDL_GetTicks();
    app_clock->tpf = now - app_clock->last_ticks;
    app_clock->last_ticks = now;
    if (app_clock->tpf < DEFAULT_TPF)
        SDL_Delay(DEFAULT_TPF - app_clock->tpf);
}
















