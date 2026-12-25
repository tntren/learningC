#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_timer.h>

#define WIDTH 650
#define HEIGHT 650
#define BLOCK_SIZE 50
#define DEBUG true

struct Snake {
    int x;
    int y;
    int frames;
    char dir;
};

struct Apple {
    int x;
    int y;
};

void debug(SDL_Renderer* renderer) {
    if (DEBUG) {
        for (int x = 0; x < WIDTH; x = x + BLOCK_SIZE) {
            for (int y = 0; y < HEIGHT; y = y + BLOCK_SIZE) {
                SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
                SDL_RenderLine(renderer, 0, y, WIDTH, y);
            }
            SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
            SDL_RenderLine(renderer, x, 0, x, HEIGHT);
        }
    }
}

void quit(void) {
    SDL_Quit();
}

void init(SDL_Window** window, SDL_Renderer** renderer) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        printf("SDL_Init VIDEO failed.\n");
    }
    if (!SDL_CreateWindowAndRenderer("snake", WIDTH, HEIGHT, 0, window, renderer)) {
        SDL_Log("SDL_CreateWindowAndRenderer failed.\n");
        quit();
    }
    SDL_Log("intialized.\n");
}

char queryInput(const bool* keys, struct Snake head) {
    if (keys[SDL_SCANCODE_W] || keys[SDL_SCANCODE_UP]) {
        return 'w';
    }
    if (keys[SDL_SCANCODE_A] || keys[SDL_SCANCODE_LEFT]) {
        return 'a';
    }
    if (keys[SDL_SCANCODE_S] || keys[SDL_SCANCODE_DOWN]) {
        return 's';
    }
    if (keys[SDL_SCANCODE_D] || keys[SDL_SCANCODE_RIGHT]) {
        return 'd';
    }
    return head.dir;
}

void drawStruct(SDL_Renderer* renderer, struct Snake head, struct Apple apple) {
    SDL_SetRenderDrawColor(renderer, 0, 200, 0, 255);
    SDL_FRect block = { head.x, head.y, BLOCK_SIZE, BLOCK_SIZE };
    SDL_RenderFillRect(renderer, &block);
    
    SDL_SetRenderDrawColor(renderer, 0, 0, 150, 255);
    SDL_FRect food = { apple.x, apple.y, BLOCK_SIZE, BLOCK_SIZE };
    SDL_RenderFillRect(renderer, &food);
}

int main(int argc, char* argv[]) {
    srand((unsigned)time(NULL));
    SDL_Window* window;
    SDL_Renderer* renderer;
    SDL_Event event;
    init(&window, &renderer);
    const bool* keys = SDL_GetKeyboardState(NULL);

    bool running = true;
    struct Snake head;
    head.x = 100;
    head.y = 300;
    head.dir = 'd';
    struct Apple apple;
    apple.x = 400;
    apple.y = 300;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
        }
        head.dir = queryInput(keys, head);

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        drawStruct(renderer, head, apple);
        debug(renderer);

        SDL_RenderPresent(renderer);
        SDL_DelayNS(16666667);
    }

    quit();
    return 0;
}