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
    char lastDir;
    struct Snake* tail;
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
    if ((keys[SDL_SCANCODE_W] || keys[SDL_SCANCODE_UP]) && head.lastDir != 's') {
        return 'w';
    }
    if ((keys[SDL_SCANCODE_A] || keys[SDL_SCANCODE_LEFT]) && head.lastDir != 'd') {
        return 'a';
    }
    if ((keys[SDL_SCANCODE_S] || keys[SDL_SCANCODE_DOWN]) && head.lastDir != 'w') {
        return 's';
    }
    if ((keys[SDL_SCANCODE_D] || keys[SDL_SCANCODE_RIGHT]) && head.lastDir != 'a') {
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

bool died(int x, int y) {
    if ((x >= WIDTH || x < 0) || (y >= HEIGHT || y < 0)) {
        return true;
    }
    return false;
}

bool isApple(int x, int y, struct Apple apple) {
    bool isApple = false;
    if (x == apple.x && y == apple.y) {
        isApple = true;
    }

    return isApple;
}

void randomApple(struct Apple* apple) {
    apple->x = ((rand() % 13) * BLOCK_SIZE);
    apple->y = ((rand() % 13) * BLOCK_SIZE);
}

struct Snake moveToSpot(SDL_Renderer* renderer, struct Snake* head, struct Apple* apple, bool* running) {
    switch (head->dir) {
        case 'w': {
            int dX = head->x;
            int dY = head->y - 50;
            if (died(dX, dY)) {
                *running = false;
                break;
            } else if (isApple(dX, dY, *apple)) {
                struct Snake tail;
                tail.x = head->x;
                tail.y = head->y;
                randomApple(apple);
            }
            head->y = dY;
            break;
        }
        case 'a': {
            int dX = head->x - 50;
            int dY = head->y;
            if (died(dX, dY)) {
                *running = false;
                break;
            } else if (isApple(dX, dY, *apple)) {
                randomApple(apple);
            }
            head->x = dX;
            break;
        }
        case 's': {
            int dX = head->x;
            int dY = head->y + 50;
            if (died(dX, dY)) {
                *running = false;
                break;
            } else if (isApple(dX, dY, *apple)) {
                randomApple(apple);
            }
            head->y = dY;
            break;
        }
        case 'd': {
            int dX = head->x + 50;
            int dY = head->y;
            if (died(dX, dY)) {
                *running = false;
                break;
            } else if (isApple(dX, dY, *apple)) {
                randomApple(apple);
            }
            head->x = dX;
            break;
        }
    }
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
    head.frames = 0;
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
        head.lastDir = head.dir;
        head.dir = queryInput(keys, head);

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        head.frames++;
        if (head.frames > 10 ) {
            moveToSpot(renderer, &head, &apple, &running);
            head.frames = 0;
        }

        drawStruct(renderer, head, apple);
        debug(renderer);

        SDL_RenderPresent(renderer);
        SDL_DelayNS(16666667);
    }

    quit();
    return 0;
}