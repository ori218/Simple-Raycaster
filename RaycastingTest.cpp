#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>
#include <cmath>

#define mapWidth 24
#define mapHeight 24
#define screenWidth 1920
#define screenHeight 1080

struct Vec2 {
    float x, y;
};

// player variables
float moveSpeed = 10;
float rotationSpeed = 3;
Vec2 pos = { 12, 12 }, dir = { 0, 1 }, plane = { 0.66, 0 };
float size = 0.05f;

// world map;
int worldMap[24][24] =
{
  {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,1,0,0,0,1,0,0,1,0,1,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,1,0,0,0,1,0,0,1,0,1,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,1,0,0,0,1,0,0,1,0,1,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,1,0,0,0,1,0,0,1,0,1,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,1,0,0,0,1,0,0,1,0,1,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,1,0,0,0,1,0,0,1,0,1,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,1,0,0,0,1,0,0,1,0,1,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,1,0,0,0,1,0,0,1,0,1,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,1,0,0,0,1,0,0,1,0,1,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,1,0,0,0,1,0,0,1,0,1,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,1,0,0,0,1,0,0,1,0,1,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,1,0,0,0,1,0,0,1,0,1,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,1,0,0,0,1,0,0,1,0,1,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,1,0,0,0,1,0,0,1,0,1,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
};

void drawStrip(SDL_Renderer* renderer, int x, int height, SDL_Color color) {
    int top = (screenHeight - height) / 2;
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, 255);
    SDL_RenderDrawLine(renderer, x, top, x, top + height);
}

int main() {
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window* window = SDL_CreateWindow(
        "Raycaster",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        screenWidth,
        screenHeight,
        0
    );

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    bool running = true;
    SDL_Event event;

    float currentTime = 0, lastTime = 0, deltaTime = 0;

    while (running) {
        const Uint8* keys = SDL_GetKeyboardState(NULL);
        lastTime = currentTime;
        currentTime = SDL_GetTicks();
        deltaTime = (currentTime - lastTime) / 1000.0f;


        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) running = false;
            if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE) running = false;
        }

        if (keys[SDL_SCANCODE_W])
        {
            int newX = (int)(pos.x + dir.x * moveSpeed * deltaTime);
            if (worldMap[newX][(int)pos.y] == 0 && worldMap[newX][int(pos.y + size)] == 0 && worldMap[newX][int(pos.y - size)] == 0)
            {
                pos.x += dir.x * moveSpeed * deltaTime;
                
            }
            int newY = (int)(pos.y + dir.y * moveSpeed * deltaTime);
            if (worldMap[(int)pos.x][newY] == 0 && worldMap[int(pos.x + size)][newY] == 0 && worldMap[int(pos.x - size)][newY] == 0)
            {
                pos.y += dir.y * moveSpeed * deltaTime;
            }
        }

        if (keys[SDL_SCANCODE_S])
        {
            int newX = (int)(pos.x - dir.x * moveSpeed * deltaTime);
            if (worldMap[newX][(int)pos.y] == 0 && worldMap[newX][int(pos.y + size)] == 0 && worldMap[newX][int(pos.y - size)] == 0)
            {
                pos.x -= dir.x * moveSpeed * deltaTime;
            }
            int newY = (int)(pos.y - dir.y * moveSpeed * deltaTime);
            if (worldMap[(int)pos.x][newY] == 0 && worldMap[int(pos.x + size)][newY] == 0 && worldMap[int(pos.x - size)][newY] == 0)
            {
                pos.y -= dir.y * moveSpeed * deltaTime;
            }
        }

        if (keys[SDL_SCANCODE_A])
        {
            float oldDirX = dir.x;
            float oldPlaneX = plane.x;


            plane.x = plane.x * cos(rotationSpeed * deltaTime) - plane.y * sin(rotationSpeed * deltaTime);
            dir.x = dir.x * cos(rotationSpeed * deltaTime) - dir.y * sin(rotationSpeed * deltaTime);

            plane.y = oldPlaneX * sin(rotationSpeed * deltaTime) + plane.y * cos(rotationSpeed * deltaTime);
            dir.y = oldDirX * sin(rotationSpeed * deltaTime) + dir.y * cos(rotationSpeed * deltaTime);
        }

        if (keys[SDL_SCANCODE_D])
        {
            float oldDirX = dir.x;
            float oldPlaneX = plane.x;

            plane.x = plane.x * cos(rotationSpeed * deltaTime) + plane.y * sin(rotationSpeed * deltaTime);
            dir.x = dir.x * cos(rotationSpeed * deltaTime) + dir.y * sin(rotationSpeed * deltaTime);

            plane.y = -(oldPlaneX * sin(rotationSpeed * deltaTime)) + plane.y * cos(rotationSpeed * deltaTime);
            dir.y = -(oldDirX * sin(rotationSpeed * deltaTime)) + dir.y * cos(rotationSpeed * deltaTime);
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 135, 206, 235, 255);
        SDL_Rect skyRect = { 0, 0, screenWidth, screenHeight/2 };
        SDL_RenderFillRect(renderer, &skyRect);

        SDL_SetRenderDrawColor(renderer, 34, 139, 34, 255);
        SDL_Rect groundRect = { 0, screenHeight / 2, screenWidth, screenHeight / 2 };
        SDL_RenderFillRect(renderer, &groundRect);

        for (int i = 0; i < screenWidth; i++)
        {
            float cameraX = (float)i / (screenWidth / 2.0f) - 1;
            Vec2 rayDir = { dir.x + plane.x * cameraX, dir.y + plane.y * cameraX };

            int mapX = (int)pos.x;
            int mapY = (int)pos.y;

            float deltaDistX = abs(1.0f / rayDir.x);
            float deltaDistY = abs(1.0f / rayDir.y);

            int stepX = rayDir.x >= 0 ? 1 : -1;
            int stepY = rayDir.y >= 0 ? 1 : -1;

            float sideDistX = (stepX == 1 ? (mapX + 1 - pos.x) : (pos.x - mapX)) * deltaDistX;
            float sideDistY = (stepY == 1 ? (mapY + 1 - pos.y) : (pos.y - mapY)) * deltaDistY;

            bool hit = false;
            int side = 0;

            while (!hit)
            {
                if (sideDistX < sideDistY)
                {
                    sideDistX += deltaDistX;
                    mapX += stepX;
                    if (worldMap[mapX][mapY] == 1)
                    {
                        hit = true;
                    }
                    side = 0;
                }
                else {
                    sideDistY += deltaDistY;
                    mapY += stepY;
                    if (worldMap[mapX][mapY] == 1)
                    {
                        hit = true;
                    }
                    side = 1;
                }
            }

            SDL_Color color = side == 0 ? SDL_Color{ 255, 255, 255, 255 } : SDL_Color{ 192, 192, 192, 255 };

            float perpDist = side == 0 ? sideDistX - deltaDistX : sideDistY - deltaDistY;
            drawStrip(renderer, i, (int)(screenHeight / perpDist), color);
        }


        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}