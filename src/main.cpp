#include <memory>

#include "raylib.h"
#include "constants.hpp"
#include "paddle.hpp"
#include "ball.hpp"
#include "gamevalues.hpp"

int main() {
  InitWindow(constants::WINDOW_WIDTH, constants::WINDOW_HEIGHT, "Pong");
  SetTargetFPS(60);

  auto leftPaddle = std::make_unique<Paddle>(Vector2(constants::PADDING, constants::WINDOW_HEIGHT / 2 - constants::PADDLE_HEIGHT / 2), KEY_W, KEY_S);
  auto rightPaddle = std::make_unique<Paddle>(Vector2(constants::WINDOW_WIDTH - constants::PADDLE_WIDTH - constants::PADDING, constants::WINDOW_HEIGHT / 2 - constants::PADDLE_HEIGHT / 2), KEY_UP, KEY_DOWN);

  auto ball = std::make_unique<Ball>();

  leftPaddle->Awake();
  rightPaddle->Awake();

  ball->Awake();

  while (!WindowShouldClose()) {
    const float frameDelta = GetFrameTime();

    leftPaddle->Tick(frameDelta);
    rightPaddle->Tick(frameDelta);

    ball->Tick(frameDelta, leftPaddle->Position(), rightPaddle->Position());

    BeginDrawing();
    ClearBackground(BLACK);
    
    leftPaddle->Render();
    rightPaddle->Render();

    ball->Render();

    // Middle line
    for (auto i = 0; i < (constants::WINDOW_HEIGHT - 50) / 50; ++i) {
      DrawRectangle(constants::WINDOW_WIDTH / 2 - 2, 50 * i + 30, 4, 30, WHITE);
    }

    // Score counters
    DrawText(std::to_string(gamevalues::leftScore).c_str(), constants::WINDOW_WIDTH / 4, 80, 80, WHITE);
    DrawText(std::to_string(gamevalues::rightScore).c_str(), constants::WINDOW_WIDTH / 4 * 3, 80, 80, WHITE);

    EndDrawing();
  }

  CloseWindow();
  return 0;
}
