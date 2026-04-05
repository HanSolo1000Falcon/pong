#include <iostream>

#include "raylib.h"
#include "paddle.hpp"
#include "constants.hpp"

Vector2 Paddle::Position() { return currentPosition; }

void Paddle::Tick(const float &frameDelta, const Vector2 &ballPosition) {
  if (currentPosition.y < constants::PADDING) { currentPosition.y = constants::PADDING; }
  else if (currentPosition.y > constants::WINDOW_HEIGHT - constants::PADDLE_HEIGHT - constants::PADDING) { currentPosition.y = constants::WINDOW_HEIGHT - constants::PADDLE_HEIGHT - constants::PADDING; }

  if (bot) {
    if (timeSinceLastMovement > 0.15) {
      timeSinceLastMovement = 0;
      botMovementIndex = currentPosition.y < ballPosition.y - 4 ? botMovementIndex = 2 : currentPosition.y > ballPosition.y + 4 ? botMovementIndex = 1 : botMovementIndex = 0;
    }

    timeSinceLastMovement += frameDelta;
    switch (botMovementIndex) {
      case 1:
        currentPosition.y -= constants::PADDLE_SPEED * frameDelta;
        break;

      case 2:
        currentPosition.y += constants::PADDLE_SPEED * frameDelta;
        break;
    }
    return;
  }

  if (IsKeyDown(upBind)) { currentPosition.y -= constants::PADDLE_SPEED * frameDelta; }
  else if (IsKeyDown(downBind)) { currentPosition.y += constants::PADDLE_SPEED * frameDelta; }
}  

void Paddle::Render() {
  DrawRectangleV(currentPosition, constants::PADDLE_TRANSFORM, WHITE);
}

void Paddle::Awake() {
  std::cout << "Initializing paddle...\n";
  currentPosition = startPosition; 
}
