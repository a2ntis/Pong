#include <raylib.h>
#include <cmath>

static float clampf(float value, float min, float max)
{
    return value < min ? min : value > max ? max : value;
}

int main()
{
    const int W = 1280, H = 720;
    InitWindow(W, H, "Pong: Tennis for Two");

    const float PADDLE_WIDTH = 20.0f, PADDLE_HEIGHT = 140.0f, PADDLE_SPEED = 550.0f, BALL_RADIUS = 12.0f, BALL_SPEED = 440.0f;
    const int WIN_SCORE = 5;
    Rectangle left = { 40.0f, H / 2.0f - PADDLE_HEIGHT / 2.0f, PADDLE_WIDTH, PADDLE_HEIGHT };
    Rectangle right = { W - 40.0f - PADDLE_WIDTH, H / 2.0f - PADDLE_HEIGHT / 2.0f, PADDLE_WIDTH, PADDLE_HEIGHT };
    Vector2 ball = { W / 2.0f, H / 2.0f };
    Vector2 speed = { BALL_SPEED, -BALL_SPEED };

    int scoreL = 0, scoreR = 0;
    bool paused = false;
    bool gameOver = false;
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        if (IsKeyPressed(KEY_P)) paused = !paused;
        if (IsKeyPressed(KEY_R))
        {
            scoreL = scoreR = 0;
            ball = { W / 2.0f, H / 2.0f };
            speed = { BALL_SPEED, -BALL_SPEED };
            paused = false;
            gameOver = false;
        }

        if (!paused && !gameOver)
        {
            if (IsKeyDown(KEY_W)) left.y -= PADDLE_SPEED * dt;
            if (IsKeyDown(KEY_S)) left.y += PADDLE_SPEED * dt;
            if (IsKeyDown(KEY_UP)) right.y -= PADDLE_SPEED * dt;
            if (IsKeyDown(KEY_DOWN)) right.y += PADDLE_SPEED * dt;

            left.y = clampf(left.y, 0, H - PADDLE_HEIGHT);
            right.y = clampf(right.y, 0, H - PADDLE_HEIGHT);

            ball.x += speed.x * dt;
            ball.y += speed.y * dt;

            if (ball.y <= BALL_RADIUS || ball.y >= H - BALL_RADIUS) speed.y *= -1;

            if (CheckCollisionCircleRec(ball, BALL_RADIUS, left))
            {
                ball.x = left.x + left.width + BALL_RADIUS;
                speed.x = fabsf(speed.x) * 1.02f;
                speed.y = BALL_SPEED * ((ball.y - (left.y + PADDLE_HEIGHT / 2)) / (PADDLE_HEIGHT / 2));
            }
            else if (CheckCollisionCircleRec(ball, BALL_RADIUS, right))
            {
                ball.x = right.x - BALL_RADIUS;
                speed.x = -fabsf(speed.x) * 1.02f;
                speed.y = BALL_SPEED * ((ball.y - (right.y + PADDLE_HEIGHT / 2)) / (PADDLE_HEIGHT / 2));
            }

            if (ball.x < -BALL_RADIUS)
            {
                scoreR++;
                if (scoreR >= WIN_SCORE) gameOver = true;
                else
                {
                    ball = { W / 2.0f, H / 2.0f };
                    speed = { BALL_SPEED, -BALL_SPEED };
                }
            }
            else if (ball.x > W + BALL_RADIUS)
            {
                scoreL++;
                if (scoreL >= WIN_SCORE) gameOver = true;
                else
                {
                    ball = { W / 2.0f, H / 2.0f };
                    speed = { -BALL_SPEED, BALL_SPEED };
                }
            }
        }

        BeginDrawing();
        ClearBackground(BLACK);

        DrawLine(W / 2, 0, W / 2, H, GRAY);
        DrawText("PONG", W / 2 - 60, 20, 40, LIGHTGRAY);
        DrawText(TextFormat("%i", scoreL), W / 2 - 140, 90, 60, WHITE);
        DrawText(TextFormat("%i", scoreR), W / 2 + 100, 90, 60, WHITE);

        DrawRectangleRec(left, WHITE);
        DrawRectangleRec(right, WHITE);
        DrawCircleV(ball, BALL_RADIUS, WHITE);

        DrawText("W/S", 30, 20, 20, LIGHTGRAY);
        DrawText("UP/DOWN", W - 115, 20, 20, LIGHTGRAY);
        DrawText("P - Pause    R - Restart", W / 2 - 140, H - 50, 20, LIGHTGRAY);

        if (paused)
        {
            DrawRectangle(W / 2 - 220, H / 2 - 70, 440, 120, Fade(BLACK, 0.7f));
            DrawText("PAUSED", W / 2 - 70, H / 2 - 20, 50, YELLOW);
        }
        if (gameOver)
        {
            const char *winner = scoreL > scoreR ? "LEFT WINS!" : "RIGHT WINS!";
            DrawRectangle(W / 2 - 280, H / 2 - 100, 560, 200, Fade(BLACK, 0.8f));
            DrawText("GAME OVER", W / 2 - 130, H / 2 - 60, 50, RED);
            DrawText(winner, W / 2 - 90, H / 2 - 10, 40, WHITE);
            DrawText("Press R to Restart", W / 2 - 110, H / 2 + 50, 20, LIGHTGRAY);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}