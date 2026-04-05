#include <iostream>

#include "raylib.h"
#include "paddle.hpp"
#include "constants.hpp"

Vector2 Paddle::Position() { return currentPosition; }

void Paddle::Tick(const float &frameDelta) {
  if (IsKeyDown(upBind)) { currentPosition.y -= constants::PADDLE_SPEED * frameDelta; }
  else if (IsKeyDown(downBind)) { currentPosition.y += constants::PADDLE_SPEED * frameDelta; }

  if (currentPosition.y < constants::PADDING) { currentPosition.y = constants::PADDING; }
  else if (currentPosition.y > constants::WINDOW_HEIGHT - constants::PADDLE_HEIGHT - constants::PADDING) { currentPosition.y = constants::WINDOW_HEIGHT - constants::PADDLE_HEIGHT - constants::PADDING; }
}

void Paddle::Render() {
  DrawRectangleV(currentPosition, constants::PADDLE_TRANSFORM, WHITE);
}

void Paddle::Awake() {
  std::cout << "Initializing paddle...\n";
  currentPosition = startPosition; 
}
