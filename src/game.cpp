#include <string>
#include <memory>

#include "game.hpp"
#include "ball.hpp"
#include "raylib.h"
#include "paddle.hpp"
#include "constants.hpp"

Game Game::GameInstance;

Game::Game() {
  leftScore = 0;
  rightScore = 0;
}

void Game::IncrementLeftScore() { ++leftScore; }
void Game::IncrementRightScore() { ++rightScore; }

int Game::GetLeftScore() { return leftScore; }
int Game::GetRightScore() { return rightScore; }

void Game::Run(const bool &bot) {
  auto leftPaddle = std::make_unique<Paddle>(Vector2(constants::PADDING, constants::WINDOW_HEIGHT / 2 - constants::PADDLE_HEIGHT / 2 - 10), KEY_W, KEY_S, false);
  auto rightPaddle = std::make_unique<Paddle>(Vector2(constants::WINDOW_WIDTH - constants::PADDLE_WIDTH - constants::PADDING + 10, constants::WINDOW_HEIGHT / 2 - constants::PADDLE_HEIGHT / 2), KEY_UP, KEY_DOWN, bot);

  auto ball = std::make_unique<Ball>();

  leftPaddle->Awake();
  rightPaddle->Awake();

  ball->Awake();

  while (!WindowShouldClose()) {
    const float frameDelta = GetFrameTime();
    const auto ballPosition = ball->Position();

    leftPaddle->Tick(frameDelta, ballPosition);
    rightPaddle->Tick(frameDelta, ballPosition);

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
    DrawText(std::to_string(leftScore).c_str(), constants::WINDOW_WIDTH / 4, 80, 80, WHITE);
    DrawText(std::to_string(rightScore).c_str(), constants::WINDOW_WIDTH / 4 * 3, 80, 80, WHITE);

    EndDrawing();
  }

  CloseWindow();
}
