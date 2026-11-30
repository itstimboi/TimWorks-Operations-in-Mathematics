#include <TWOM/TWOM.h>
#include <TWAPI/TWAPI.h>

#include <windows.h>
#include <stdio.h>

/* ============================================================
   Pong - TWOM + TWAPI
   C89
   ============================================================ */

#define SCREEN_WIDTH  800
#define SCREEN_HEIGHT 600

#define PADDLE_WIDTH  12
#define PADDLE_HEIGHT 100

#define BALL_SIZE     12

#define PLAYER_SPEED  400.0f
#define BALL_SPEED   350.0f

#define COLOR_BLACK  0x00000000u
#define COLOR_WHITE  0x00FFFFFFu

typedef struct Paddle
{
    float y;
} Paddle;

typedef struct Ball
{
    TWOM_Vector2f position;
    TWOM_Vector2f velocity;
} Ball;

/* 5x7 digit font */
static const unsigned char digits[10][7] =
{
    { 14, 17, 19, 21, 25, 17, 14 }, /* 0 */
    {  4, 12,  4,  4,  4,  4, 14 }, /* 1 */
    { 14, 17,  1,  2,  4,  8, 31 }, /* 2 */
    { 30,  1,  1, 14,  1,  1, 30 }, /* 3 */
    {  2,  6, 10, 18, 31,  2,  2 }, /* 4 */
    { 31, 16, 16, 30,  1,  1, 30 }, /* 5 */
    { 14, 16, 16, 30, 17, 17, 14 }, /* 6 */
    { 31,  1,  2,  4,  8,  8,  8 }, /* 7 */
    { 14, 17, 17, 14, 17, 17, 14 }, /* 8 */
    { 14, 17, 17, 15,  1,  1, 14 }  /* 9 */
};

/* ============================================================
   Timing
   ============================================================ */

static double GetDeltaTime(void)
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
        return 0.0;
    }

    QueryPerformanceCounter(&current);

    dt = (double)(current.QuadPart - previous.QuadPart)
       / (double)frequency.QuadPart;

    previous = current;

    /* Prevent giant physics steps */
    if (dt > 0.05)
        dt = 0.05;

    return dt;
}

/* ============================================================
   Drawing
   ============================================================ */

static void DrawDigit(
    TWAPI_Framebuffer* framebuffer,
    int digit,
    int x,
    int y,
    int scale)
{
    int row;
    int column;

    if (digit < 0 || digit > 9)
        return;

    for (row = 0; row < 7; ++row)
    {
        for (column = 0; column < 5; ++column)
        {
            if (digits[digit][row] & (1 << (4 - column)))
            {
                TWAPI_FillRect(
                    framebuffer,
                    x + column * scale,
                    y + row * scale,
                    scale,
                    scale,
                    COLOR_WHITE);
            }
        }
    }
}

static void DrawCenterLine(TWAPI_Framebuffer* framebuffer)
{
    int y;

    for (y = 0; y < SCREEN_HEIGHT; y += 24)
    {
        TWAPI_FillRect(
            framebuffer,
            SCREEN_WIDTH / 2 - 2,
            y,
            4,
            12,
            COLOR_WHITE);
    }
}

static void DrawScore(
    TWAPI_Framebuffer* framebuffer,
    int player1Score,
    int player2Score)
{
    DrawDigit(
        framebuffer,
        player1Score,
        SCREEN_WIDTH / 2 - 60,
        30,
        6);

    DrawDigit(
        framebuffer,
        player2Score,
        SCREEN_WIDTH / 2 + 24,
        30,
        6);
}

static void DrawGame(
    TWAPI_Framebuffer* framebuffer,
    Paddle player1,
    Paddle player2,
    Ball ball,
    int player1Score,
    int player2Score)
{
    TWAPI_Clear(framebuffer, COLOR_BLACK);

    DrawCenterLine(framebuffer);

    /* Player 1 */
    TWAPI_FillRect(
        framebuffer,
        30,
        (int)player1.y,
        PADDLE_WIDTH,
        PADDLE_HEIGHT,
        COLOR_WHITE);

    /* Player 2 */
    TWAPI_FillRect(
        framebuffer,
        SCREEN_WIDTH - 30 - PADDLE_WIDTH,
        (int)player2.y,
        PADDLE_WIDTH,
        PADDLE_HEIGHT,
        COLOR_WHITE);

    /* Ball */
    TWAPI_FillRect(
        framebuffer,
        (int)ball.position.x,
        (int)ball.position.y,
        BALL_SIZE,
        BALL_SIZE,
        COLOR_WHITE);

    DrawScore(framebuffer, player1Score, player2Score);
}

/* ============================================================
   Game logic
   ============================================================ */

static void ResetBall(Ball* ball, float direction)
{
    ball->position.x = SCREEN_WIDTH / 2.0f - BALL_SIZE / 2.0f;
    ball->position.y = SCREEN_HEIGHT / 2.0f - BALL_SIZE / 2.0f;

    ball->velocity.x = BALL_SPEED * direction;
    ball->velocity.y = 150.0f;
}

static void UpdatePaddle(
    Paddle* paddle,
    float direction,
    float dt)
{
    paddle->y += direction * PLAYER_SPEED * dt;

    if (paddle->y < 0.0f)
        paddle->y = 0.0f;

    if (paddle->y > SCREEN_HEIGHT - PADDLE_HEIGHT)
        paddle->y = SCREEN_HEIGHT - PADDLE_HEIGHT;
}

static void UpdateBall(
    Ball* ball,
    Paddle player1,
    Paddle player2,
    int* player1Score,
    int* player2Score,
    float dt,
    TWAPI_Audio* hitSfx,
    TWAPI_Audio* scoreSfx)
{
    float paddleCenter;
    float hitOffset;

    TWOM_Vector2f movement;

    /* Vector-based movement */
    movement = TWOM_Vector2f_Scale(ball->velocity, dt);

    ball->position = TWOM_Vector2f_Add(
        ball->position,
        movement);

    /* Top and bottom collision */
    if (ball->position.y <= 0.0f)
    {
        ball->position.y = 0.0f;
        ball->velocity.y = -ball->velocity.y;
    }

    if (ball->position.y >= SCREEN_HEIGHT - BALL_SIZE)
    {
        ball->position.y = SCREEN_HEIGHT - BALL_SIZE;
        ball->velocity.y = -ball->velocity.y;
    }

    /* Player 1 collision */
    if (ball->velocity.x < 0.0f &&
        ball->position.x <= 30 + PADDLE_WIDTH &&
        ball->position.x + BALL_SIZE >= 30)
    {
        if (ball->position.y + BALL_SIZE >= player1.y &&
            ball->position.y <= player1.y + PADDLE_HEIGHT)
        {
            ball->position.x = 30 + PADDLE_WIDTH;

            ball->velocity.x = -ball->velocity.x;

            paddleCenter = player1.y + PADDLE_HEIGHT / 2.0f;

            hitOffset =
                (ball->position.y + BALL_SIZE / 2.0f)
                - paddleCenter;

            ball->velocity.y = hitOffset * 5.0f;

            TWAPI_PlayAudio(hitSfx);
        }
    }

    /* Player 2 collision */
    if (ball->velocity.x > 0.0f &&
        ball->position.x + BALL_SIZE >=
            SCREEN_WIDTH - 30 - PADDLE_WIDTH &&
        ball->position.x <= SCREEN_WIDTH - 30)
    {
        if (ball->position.y + BALL_SIZE >= player2.y &&
            ball->position.y <= player2.y + PADDLE_HEIGHT)
        {
            ball->position.x =
                SCREEN_WIDTH - 30 - PADDLE_WIDTH - BALL_SIZE;

            ball->velocity.x = -ball->velocity.x;

            paddleCenter = player2.y + PADDLE_HEIGHT / 2.0f;

            hitOffset =
                (ball->position.y + BALL_SIZE / 2.0f)
                - paddleCenter;

            ball->velocity.y = hitOffset * 5.0f;

            TWAPI_PlayAudio(hitSfx);
        }
    }

    /* Player 2 scores */
    if (ball->position.x < 0.0f)
    {
        ++(*player2Score);

        ResetBall(ball, -1.0f);

        TWAPI_PlayAudio(scoreSfx);
    }

    /* Player 1 scores */
    if (ball->position.x > SCREEN_WIDTH)
    {
        ++(*player1Score);

        ResetBall(ball, 1.0f);

        TWAPI_PlayAudio(scoreSfx);
    }
}

/* ============================================================
   Main
   ============================================================ */

int main(void)
{
    TWAPI_Window* window;
    TWAPI_Framebuffer* framebuffer;
    TWAPI_Audio* hitSfx;
    TWAPI_Audio* scoreSfx;

    Paddle player1;
    Paddle player2;

    Ball ball;

    int player1Score;
    int player2Score;

    float p1Direction;
    float p2Direction;

    double dt;

    if (!TWAPI_Init())
    {
        printf("TWAPI_Init failed.\n");
        return 1;
    }

    window = TWAPI_CreateWindow(
        100,
        100,
        SCREEN_WIDTH,
        SCREEN_HEIGHT,
        "Pong - TWOM + TWAPI");

    if (window == NULL)
    {
        printf("Window creation failed.\n");
        TWAPI_ShutDown();
        return 1;
    }

    framebuffer = TWAPI_CreateFramebuffer(
        SCREEN_WIDTH,
        SCREEN_HEIGHT);

    if (framebuffer == NULL)
    {
        printf("Framebuffer creation failed.\n");
        TWAPI_DestroyWindow(window);
        TWAPI_ShutDown();
        return 1;
    }

    hitSfx = TWAPI_LoadAudio("sfx/hit.wav");
    scoreSfx = TWAPI_LoadAudio("sfx/score.wav");

    player1.y = SCREEN_HEIGHT / 2.0f - PADDLE_HEIGHT / 2.0f;
    player2.y = SCREEN_HEIGHT / 2.0f - PADDLE_HEIGHT / 2.0f;

    player1Score = 0;
    player2Score = 0;

    ResetBall(&ball, 1.0f);

    /* Initialize timing */
    GetDeltaTime();

    while (!TWAPI_WindowShouldClose(window))
    {
        TWAPI_PollEvents();

        if (TWAPI_IsKeyDown(window, TWAPI_KEY_ESCAPE))
            break;

        dt = GetDeltaTime();

        /* Player 1 input */
        p1Direction = 0.0f;

        if (TWAPI_IsKeyDown(window, TWAPI_KEY_W))
            p1Direction -= 1.0f;

        if (TWAPI_IsKeyDown(window, TWAPI_KEY_S))
            p1Direction += 1.0f;

        /* Player 2 input */
        p2Direction = 0.0f;

        if (TWAPI_IsKeyDown(window, TWAPI_KEY_UP))
            p2Direction -= 1.0f;

        if (TWAPI_IsKeyDown(window, TWAPI_KEY_DOWN))
            p2Direction += 1.0f;

        UpdatePaddle(&player1, p1Direction, (float)dt);
        UpdatePaddle(&player2, p2Direction, (float)dt);

        UpdateBall(
            &ball,
            player1,
            player2,
            &player1Score,
            &player2Score,
            (float)dt,
            hitSfx,
            scoreSfx);

        DrawGame(
            framebuffer,
            player1,
            player2,
            ball,
            player1Score,
            player2Score);

        TWAPI_Present(window, framebuffer);

        /* Yield some CPU time */
        Sleep(1);
    }

    TWAPI_DestroyFramebuffer(framebuffer);
    TWAPI_DestroyWindow(window);
    TWAPI_ShutDown();

    return 0;
}