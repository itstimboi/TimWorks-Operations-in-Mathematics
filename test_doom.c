#include <TWAPI/TWAPI.h>
#include <TWOM/TWOM.h>

#include <windows.h>
#include <math.h>
#include <stdlib.h>

#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 480

#define MAP_WIDTH 16
#define MAP_HEIGHT 16

#define TEX_WIDTH 64
#define TEX_HEIGHT 64

#define TEXTURE_COUNT 4

#define PI 3.14159265358979323846

#define PLAYER_SPEED 3.0f
#define PLAYER_ROT_SPEED 2.0f

#define PLAYER_HEIGHT 0.50f
#define CEILING_HEIGHT 1.0f

#define HORIZON (SCREEN_HEIGHT / 2)

typedef struct
{
    int solid;
    float wallHeight;

    int wallTexture;
    int floorTexture;
    int ceilingTexture;
} Doom_Cell;

static Doom_Cell worldMap[MAP_HEIGHT][MAP_WIDTH];
static float zBuffer[SCREEN_HEIGHT][SCREEN_WIDTH];

static unsigned int wallTextures[TEXTURE_COUNT][TEX_WIDTH][TEX_HEIGHT];
static unsigned int floorTextures[TEXTURE_COUNT][TEX_WIDTH][TEX_HEIGHT];
static unsigned int ceilingTextures[TEXTURE_COUNT][TEX_WIDTH][TEX_HEIGHT];

static TWOM_Vector2f playerPosition = { 2.5f, 2.5f };
static float playerAngle = 0.0f;

/* ========================================================= */
/* COLORS                                                    */
/* ========================================================= */

static unsigned int Doom_RGB(int r, int g, int b)
{
    return ((unsigned int)(r & 255) << 16) |
           ((unsigned int)(g & 255) << 8) |
           ((unsigned int)(b & 255));
}

static unsigned int Doom_Shade(unsigned int color, float shade)
{
    int r;
    int g;
    int b;

    if (shade < 0.0f)
        shade = 0.0f;

    if (shade > 1.0f)
        shade = 1.0f;

    r = (int)(((color >> 16) & 255) * shade);
    g = (int)(((color >> 8) & 255) * shade);
    b = (int)((color & 255) * shade);

    return Doom_RGB(r, g, b);
}

/* ========================================================= */
/* FRAMEBUFFER                                               */
/* ========================================================= */

static void Doom_PutPixel(
    TWAPI_Framebuffer* fb,
    int x,
    int y,
    unsigned int color)
{
    unsigned int* pixels;
    int pitchPixels;

    if (x < 0 || y < 0 ||
        x >= fb->width ||
        y >= fb->height)
        return;

    pixels = fb->pixels;
    pitchPixels = fb->pitch / sizeof(unsigned int);

    pixels[y * pitchPixels + x] = color;
}

static void Doom_FillRect(
    TWAPI_Framebuffer* fb,
    int x,
    int y,
    int width,
    int height,
    unsigned int color)
{
    int xx;
    int yy;

    for (yy = y; yy < y + height; ++yy)
    {
        for (xx = x; xx < x + width; ++xx)
        {
            Doom_PutPixel(fb, xx, yy, color);
        }
    }
}

/* ========================================================= */
/* MAP                                                       */
/* ========================================================= */

static void Doom_InitMap(void)
{
    int x;
    int y;

    /* Default empty cells. */
    for (y = 0; y < MAP_HEIGHT; ++y)
    {
        for (x = 0; x < MAP_WIDTH; ++x)
        {
            worldMap[y][x].solid = 0;
            worldMap[y][x].wallHeight = 1.0f;
            worldMap[y][x].wallTexture = 0;
            worldMap[y][x].floorTexture = 0;
            worldMap[y][x].ceilingTexture = 0;
        }
    }

    /* Border walls. */
    for (x = 0; x < MAP_WIDTH; ++x)
    {
        worldMap[0][x].solid = 1;
        worldMap[MAP_HEIGHT - 1][x].solid = 1;
    }

    for (y = 0; y < MAP_HEIGHT; ++y)
    {
        worldMap[y][0].solid = 1;
        worldMap[y][MAP_WIDTH - 1].solid = 1;
    }

    /* Main structure. */
    for (y = 4; y < 12; ++y)
    {
        worldMap[y][5].solid = 1;
        worldMap[y][5].wallHeight = 1.5f;
        worldMap[y][5].wallTexture = 1;
    }

    for (y = 4; y < 12; ++y)
    {
        worldMap[y][8].solid = 1;
        worldMap[y][8].wallHeight = 1.0f;
        worldMap[y][8].wallTexture = 0;
    }

    /* Small elevated wall sections. */
    worldMap[3][3].solid = 1;
    worldMap[3][3].wallHeight = 2.0f;
    worldMap[3][3].wallTexture = 2;

    worldMap[3][4].solid = 1;
    worldMap[3][4].wallHeight = 2.0f;
    worldMap[3][4].wallTexture = 2;

    worldMap[12][3].solid = 1;
    worldMap[12][3].wallHeight = 0.5f;
    worldMap[12][3].wallTexture = 3;

    /* Different floor materials. */
    for (y = 1; y < 15; ++y)
    {
        for (x = 1; x < 15; ++x)
        {
            if (x < 5)
                worldMap[y][x].floorTexture = 0;
            else if (x < 8)
                worldMap[y][x].floorTexture = 1;
            else
                worldMap[y][x].floorTexture = 2;
        }
    }

    /* Different ceiling materials. */
    for (y = 1; y < 15; ++y)
    {
        for (x = 1; x < 15; ++x)
        {
            if (y < 6)
                worldMap[y][x].ceilingTexture = 0;
            else if (y < 10)
                worldMap[y][x].ceilingTexture = 1;
            else
                worldMap[y][x].ceilingTexture = 2;
        }
    }
}

static int Doom_IsWall(int x, int y)
{
    if (x < 0 || y < 0 ||
        x >= MAP_WIDTH ||
        y >= MAP_HEIGHT)
        return 1;

    return worldMap[y][x].solid;
}

/* ========================================================= */
/* PROCEDURAL TEXTURES                                        */
/* ========================================================= */

static void Doom_GenerateTextures(void)
{
    int x;
    int y;
    int t;

    for (t = 0; t < TEXTURE_COUNT; ++t)
    {
        for (y = 0; y < TEX_HEIGHT; ++y)
        {
            for (x = 0; x < TEX_WIDTH; ++x)
            {
                int checker;
                int mortar;

                /* ---------------- Wall textures ---------------- */

                checker = ((x / 8) + (y / 8)) & 1;
                mortar = ((y % 16) == 0) || ((x % 16) == 0);

                if (t == 0)
                {
                    /* Brick. */
                    if (mortar)
                        wallTextures[t][x][y] =
                            Doom_RGB(35, 35, 35);
                    else
                        wallTextures[t][x][y] =
                            Doom_RGB(150 + checker * 15,
                                     65 + checker * 5,
                                     45);
                }
                else if (t == 1)
                {
                    /* Stone. */
                    wallTextures[t][x][y] =
                        Doom_RGB(90 + checker * 30,
                                 90 + checker * 30,
                                 100 + checker * 30);
                }
                else if (t == 2)
                {
                    /* Greenish wall. */
                    wallTextures[t][x][y] =
                        Doom_RGB(50 + checker * 20,
                                 120 + checker * 20,
                                 60 + checker * 20);
                }
                else
                {
                    /* Dark metal. */
                    wallTextures[t][x][y] =
                        Doom_RGB(65 + checker * 20,
                                 65 + checker * 20,
                                 75 + checker * 20);
                }

                /* ---------------- Floor textures ---------------- */

                checker = ((x / 8) + (y / 8)) & 1;

                if (t == 0)
                {
                    /* Tile floor. */
                    floorTextures[t][x][y] =
                        checker ?
                        Doom_RGB(90, 90, 90) :
                        Doom_RGB(60, 60, 60);
                }
                else if (t == 1)
                {
                    /* Wood. */
                    floorTextures[t][x][y] =
                        Doom_RGB(100 + (y % 8) * 2,
                                 60 + (y % 8),
                                 35);
                }
                else if (t == 2)
                {
                    /* Checker floor. */
                    floorTextures[t][x][y] =
                        checker ?
                        Doom_RGB(120, 120, 120) :
                        Doom_RGB(50, 50, 50);
                }
                else
                {
                    floorTextures[t][x][y] =
                        Doom_RGB(50, 80, 50);
                }

                /* ---------------- Ceiling textures ---------------- */

                checker = ((x / 16) + (y / 16)) & 1;

                if (t == 0)
                {
                    ceilingTextures[t][x][y] =
                        Doom_RGB(35, 35, 50);
                }
                else if (t == 1)
                {
                    ceilingTextures[t][x][y] =
                        checker ?
                        Doom_RGB(70, 70, 70) :
                        Doom_RGB(45, 45, 45);
                }
                else if (t == 2)
                {
                    ceilingTextures[t][x][y] =
                        Doom_RGB(30, 55, 30);
                }
                else
                {
                    ceilingTextures[t][x][y] =
                        Doom_RGB(60, 40, 60);
                }
            }
        }
    }
}

/* ========================================================= */
/* FLOOR AND CEILING CASTING                                  */
/* ========================================================= */


static void Doom_RenderPlanes(TWAPI_Framebuffer* fb)
{
    int x;
    int y;
    int pitchPixels;

    TWOM_Vector2f direction;
    TWOM_Vector2f plane;

    unsigned int* pixels;

    pixels = fb->pixels;
    pitchPixels = fb->pitch / sizeof(unsigned int);

    direction.x = (float)cos(playerAngle);
    direction.y = (float)sin(playerAngle);

    plane.x = -direction.y * 0.66f;
    plane.y = direction.x * 0.66f;

    for (y = 0; y < SCREEN_HEIGHT; ++y)
    {
        float rowDistance;
        float verticalOffset;
        float cameraHeight;

        TWOM_Vector2f rayLeft;
        TWOM_Vector2f rayRight;
        TWOM_Vector2f step;
        TWOM_Vector2f worldPosition;

        int isFloor;

        if (y == HORIZON)
            continue;

        isFloor = (y > HORIZON);

        cameraHeight = isFloor ?
            PLAYER_HEIGHT :
            (CEILING_HEIGHT - PLAYER_HEIGHT);

        verticalOffset = isFloor ?
            (float)(y - HORIZON) :
            (float)(HORIZON - y);

        rowDistance =
            cameraHeight * (SCREEN_HEIGHT * 0.5f) /
            verticalOffset;

        rayLeft.x = direction.x - plane.x;
        rayLeft.y = direction.y - plane.y;

        rayRight.x = direction.x + plane.x;
        rayRight.y = direction.y + plane.y;

        step.x = (rayRight.x - rayLeft.x) *
                 rowDistance / SCREEN_WIDTH;

        step.y = (rayRight.y - rayLeft.y) *
                 rowDistance / SCREEN_WIDTH;

        worldPosition.x = playerPosition.x +
                          rayLeft.x * rowDistance;

        worldPosition.y = playerPosition.y +
                          rayLeft.y * rowDistance;

        for (x = 0; x < SCREEN_WIDTH; ++x)
        {
            int cellX;
            int cellY;
            int texX;
            int texY;
            int textureID;

            unsigned int color;

            cellX = (int)floor(worldPosition.x);
            cellY = (int)floor(worldPosition.y);

            if (cellX < 0 || cellY < 0 ||
                cellX >= MAP_WIDTH ||
                cellY >= MAP_HEIGHT)
            {
                color = Doom_RGB(0, 0, 0);
            }
            else
            {
                texX = (int)(
                    (worldPosition.x - floor(worldPosition.x)) *
                    TEX_WIDTH);

                texY = (int)(
                    (worldPosition.y - floor(worldPosition.y)) *
                    TEX_HEIGHT);

                if (texX >= TEX_WIDTH)
                    texX = TEX_WIDTH - 1;

                if (texY >= TEX_HEIGHT)
                    texY = TEX_HEIGHT - 1;

                if (isFloor)
                {
                    textureID =
                        worldMap[cellY][cellX].floorTexture;

                    if (textureID < 0 ||
                        textureID >= TEXTURE_COUNT)
                        textureID = 0;

                    color = floorTextures[textureID][texX][texY];
                }
                else
                {
                    textureID =
                        worldMap[cellY][cellX].ceilingTexture;

                    if (textureID < 0 ||
                        textureID >= TEXTURE_COUNT)
                        textureID = 0;

                    color = ceilingTextures[textureID][texX][texY];
                }

                color = Doom_Shade(
                    color,
                    1.0f / (1.0f + rowDistance * 0.15f));
            }

            pixels[y * pitchPixels + x] = color;

            worldPosition.x += step.x;
            worldPosition.y += step.y;
        }
    }
}

/* ========================================================= */
/* WALL RENDERING                                             */
/* ========================================================= */

static void Doom_RenderWalls(TWAPI_Framebuffer* fb)
{
    int x;
    int y;

    TWOM_Vector2f direction;
    TWOM_Vector2f plane;

    direction.x = (float)cos(playerAngle);
    direction.y = (float)sin(playerAngle);

    plane.x = -direction.y * 0.66f;
    plane.y = direction.x * 0.66f;

    /* Reset per-pixel depth. */
    for (y = 0; y < SCREEN_HEIGHT; ++y)
    {
        for (x = 0; x < SCREEN_WIDTH; ++x)
        {
            zBuffer[y][x] = 1e30f;
        }
    }

    for (x = 0; x < SCREEN_WIDTH; ++x)
    {
        float cameraX;
        TWOM_Vector2f ray;

        int mapX;
        int mapY;

        int stepX;
        int stepY;

        float sideDistX;
        float sideDistY;

        float deltaDistX;
        float deltaDistY;

        int side;

        cameraX = 2.0f * x / (float)SCREEN_WIDTH - 1.0f;

        ray.x = direction.x + plane.x * cameraX;
        ray.y = direction.y + plane.y * cameraX;

        mapX = (int)playerPosition.x;
        mapY = (int)playerPosition.y;

        if (ray.x == 0.0f)
            deltaDistX = 1e30f;
        else
            deltaDistX = (float)fabs(1.0 / ray.x);

        if (ray.y == 0.0f)
            deltaDistY = 1e30f;
        else
            deltaDistY = (float)fabs(1.0 / ray.y);

        if (ray.x < 0.0f)
        {
            stepX = -1;
            sideDistX =
                (playerPosition.x - mapX) * deltaDistX;
        }
        else
        {
            stepX = 1;
            sideDistX =
                (mapX + 1.0f - playerPosition.x) *
                deltaDistX;
        }

        if (ray.y < 0.0f)
        {
            stepY = -1;
            sideDistY =
                (playerPosition.y - mapY) * deltaDistY;
        }
        else
        {
            stepY = 1;
            sideDistY =
                (mapY + 1.0f - playerPosition.y) *
                deltaDistY;
        }

        /*
         * Continue tracing through the map.
         * Do not stop at the first wall.
         */
        {
            int steps;
            steps = 0;

            while (steps < MAP_WIDTH * MAP_HEIGHT)
            {
                float distance;
                float wallX;
                float shade;

                int wallTop;
                int wallBottom;
                int texX;
                int textureID;

                Doom_Cell* cell;

                steps++;

                if (sideDistX < sideDistY)
                {
                    sideDistX += deltaDistX;
                    mapX += stepX;
                    side = 0;
                }
                else
                {
                    sideDistY += deltaDistY;
                    mapY += stepY;
                    side = 1;
                }

                /* Stop outside the map. */
                if (mapX < 0 || mapY < 0 ||
                    mapX >= MAP_WIDTH ||
                    mapY >= MAP_HEIGHT)
                    break;

                cell = &worldMap[mapY][mapX];

                if (!cell->solid)
                    continue;

                if (side == 0)
                {
                    distance =
                        (mapX - playerPosition.x +
                         (1 - stepX) * 0.5f) / ray.x;
                }
                else
                {
                    distance =
                        (mapY - playerPosition.y +
                         (1 - stepY) * 0.5f) / ray.y;
                }

                if (distance <= 0.001f)
                    distance = 0.001f;

                /*
                 * Project the wall's vertical span.
                 */
                wallTop = HORIZON -
                    (int)((cell->wallHeight - PLAYER_HEIGHT) *
                    (SCREEN_HEIGHT * 0.5f) / distance);

                wallBottom = HORIZON +
                    (int)(PLAYER_HEIGHT *
                    (SCREEN_HEIGHT * 0.5f) / distance);

                if (wallTop < 0)
                    wallTop = 0;

                if (wallBottom >= SCREEN_HEIGHT)
                    wallBottom = SCREEN_HEIGHT - 1;

                if (wallTop >= SCREEN_HEIGHT ||
                    wallBottom < 0)
                    continue;

                /*
                 * Horizontal wall texture coordinate.
                 */
                if (side == 0)
                    wallX = playerPosition.y +
                            distance * ray.y;
                else
                    wallX = playerPosition.x +
                            distance * ray.x;

                wallX -= (float)floor(wallX);

                texX = (int)(wallX * TEX_WIDTH);

                if (texX < 0)
                    texX = 0;

                if (texX >= TEX_WIDTH)
                    texX = TEX_WIDTH - 1;

                if ((side == 0 && ray.x > 0.0f) ||
                    (side == 1 && ray.y < 0.0f))
                {
                    texX = TEX_WIDTH - texX - 1;
                }

                textureID = cell->wallTexture;

                if (textureID < 0 ||
                    textureID >= TEXTURE_COUNT)
                    textureID = 0;

                shade = 1.0f /
                    (1.0f + distance * 0.15f);

                if (side == 1)
                    shade *= 0.70f;

                /*
                 * Draw wall pixels with per-pixel depth.
                 */
                for (y = wallTop; y <= wallBottom; ++y)
                {
                    float verticalPosition;
                    int texY;

                    unsigned int color;

                    if (distance >= zBuffer[y][x])
                        continue;

                    verticalPosition =
                        (y - wallTop) /
                        (float)(wallBottom - wallTop + 1);

                    texY = (int)(
                        verticalPosition * TEX_HEIGHT);

                    if (texY < 0)
                        texY = 0;

                    if (texY >= TEX_HEIGHT)
                        texY = TEX_HEIGHT - 1;

                    color =
                        wallTextures[textureID][texX][texY];

                    color = Doom_Shade(color, shade);

                    Doom_PutPixel(fb, x, y, color);

                    zBuffer[y][x] = distance;
                }
            }
        }
    }
}

/* ========================================================= */
/* MINIMAP                                                   */
/* ========================================================= */

static void Doom_RenderMiniMap(TWAPI_Framebuffer* fb)
{
    int x;
    int y;

    int scale;
    int offsetX;
    int offsetY;

    scale = 8;
    offsetX = 10;
    offsetY = 10;

    for (y = 0; y < MAP_HEIGHT; ++y)
    {
        for (x = 0; x < MAP_WIDTH; ++x)
        {
            unsigned int color;

            if (worldMap[y][x].solid)
                color = Doom_RGB(190, 190, 190);
            else
                color = Doom_RGB(30, 30, 30);

            Doom_FillRect(
                fb,
                offsetX + x * scale,
                offsetY + y * scale,
                scale,
                scale,
                color);
        }
    }

    Doom_FillRect(
        fb,
        offsetX + (int)(playerPosition.x * scale) - 2,
        offsetY + (int)(playerPosition.y * scale) - 2,
        5,
        5,
        Doom_RGB(255, 0, 0));
}

/* ========================================================= */
/* MOVEMENT                                                   */
/* ========================================================= */

static void Doom_MovePlayer(
    float forward,
    float sideways,
    float dt)
{
    TWOM_Vector2f direction;
    TWOM_Vector2f right;
    TWOM_Vector2f movement;

    float length;
    float newX;
    float newY;

    direction.x = (float)cos(playerAngle);
    direction.y = (float)sin(playerAngle);

    right.x = -direction.y;
    right.y = direction.x;

    movement.x = direction.x * forward +
                 right.x * sideways;

    movement.y = direction.y * forward +
                 right.y * sideways;

    length = TWOM_Vector2f_Length(movement);

    if (length > 0.0f)
        movement = TWOM_Vector2f_Scale(
            movement,
            1.0f / length);

    newX = playerPosition.x +
           movement.x * PLAYER_SPEED * dt;

    newY = playerPosition.y +
           movement.y * PLAYER_SPEED * dt;

    if (!Doom_IsWall((int)newX, (int)playerPosition.y))
        playerPosition.x = newX;

    if (!Doom_IsWall((int)playerPosition.x, (int)newY))
        playerPosition.y = newY;
}

/* ========================================================= */
/* TIME                                                       */
/* ========================================================= */

static double Doom_GetDeltaTime(void)
{
    static LARGE_INTEGER frequency;
    static LARGE_INTEGER previous;
    static int initialized = 0;

    LARGE_INTEGER current;
    double dt;

    if (!initialized)
    {
        QueryPerformanceFrequency(&frequency);
        QueryPerformanceCounter(&previous);
        initialized = 1;
        return 0.016;
    }

    QueryPerformanceCounter(&current);

    dt = (double)(current.QuadPart - previous.QuadPart) /
         (double)frequency.QuadPart;

    previous = current;

    if (dt > 0.05)
        dt = 0.05;

    if (dt < 0.0)
        dt = 0.0;

    return dt;
}

/* ========================================================= */
/* INPUT                                                      */
/* ========================================================= */

static void Doom_HandleInput(
    TWAPI_Window* window,
    float dt)
{
    if (TWAPI_IsKeyDown(window, TWAPI_KEY_LEFT))
        playerAngle -= PLAYER_ROT_SPEED * dt;

    if (TWAPI_IsKeyDown(window, TWAPI_KEY_RIGHT))
        playerAngle += PLAYER_ROT_SPEED * dt;

    if (TWAPI_IsKeyDown(window, TWAPI_KEY_W))
        Doom_MovePlayer(1.0f, 0.0f, dt);

    if (TWAPI_IsKeyDown(window, TWAPI_KEY_S))
        Doom_MovePlayer(-1.0f, 0.0f, dt);

    if (TWAPI_IsKeyDown(window, TWAPI_KEY_A))
        Doom_MovePlayer(0.0f, -1.0f, dt);

    if (TWAPI_IsKeyDown(window, TWAPI_KEY_D))
        Doom_MovePlayer(0.0f, 1.0f, dt);
}

/* ========================================================= */
/* MAIN                                                       */
/* ========================================================= */

int main(void)
{
    TWAPI_Window* window;
    TWAPI_Framebuffer* framebuffer;

    int running;

    if (!TWAPI_Init())
        return 1;

    window = TWAPI_CreateWindow(
        100,
        100,
        SCREEN_WIDTH,
        SCREEN_HEIGHT,
        "TWOM + TWAPI Height Raycaster");

    if (window == NULL)
    {
        TWAPI_ShutDown();
        return 1;
    }

    framebuffer = TWAPI_CreateFramebuffer(
        SCREEN_WIDTH,
        SCREEN_HEIGHT);

    if (framebuffer == NULL)
    {
        TWAPI_DestroyWindow(window);
        TWAPI_ShutDown();
        return 1;
    }

    Doom_InitMap();
    Doom_GenerateTextures();

    running = 1;

    while (running && !TWAPI_WindowShouldClose(window))
    {
        double dt;

        TWAPI_PollEvents();

        dt = Doom_GetDeltaTime();

        Doom_HandleInput(window, (float)dt);

        if (TWAPI_IsKeyDown(window, TWAPI_KEY_ESCAPE))
            running = 0;

        Doom_RenderPlanes(framebuffer);
        Doom_RenderWalls(framebuffer);
        Doom_RenderMiniMap(framebuffer);

        TWAPI_Present(window, framebuffer);

        Sleep(1);
    }

    TWAPI_DestroyFramebuffer(framebuffer);
    TWAPI_DestroyWindow(window);
    TWAPI_ShutDown();

    return 0;
}