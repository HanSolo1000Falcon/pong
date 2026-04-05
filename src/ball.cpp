#include <iostream>
#include <cmath>

#include "raylib.h"
#include "ball.hpp"
#include "constants.hpp"
#include "game.hpp"

Vector2 Ball::Position() { return currentPosition; }

void Ball::Tick(const float &frameDelta, Vector2 leftPaddlePosition, Vector2 rightPaddlePosition) {
  currentPosition.x += currentDirection.x * frameDelta;
  currentPosition.y += currentDirection.y * frameDelta;

  /*
   * Paddle and its collision matrix:
   *
   * [0][0]----[0][1]
   * |              |
   * |              |
   * |              |
   * |              |
   * |              |
   * |              |
   * |              |
   * |              |
   * [1][0]----[1][1]
   */

  const Vector2 leftPaddleCollisionMatrix[2][2] = {
    { leftPaddlePosition, Vector2(leftPaddlePosition.x + constants::PADDLE_WIDTH, leftPaddlePosition.y) },
    { Vector2(leftPaddlePosition.x, leftPaddlePosition.y + constants::PADDLE_HEIGHT), Vector2(leftPaddlePosition.x + constants::PADDLE_WIDTH, leftPaddlePosition.y + constants::PADDLE_HEIGHT) }
  };

  const Vector2 rightPaddleCollisionMatrix[2][2] = {
    { rightPaddlePosition, Vector2(rightPaddlePosition.x + constants::PADDLE_WIDTH, rightPaddlePosition.y) },
    { Vector2(rightPaddlePosition.x, rightPaddlePosition.y + constants::PADDLE_HEIGHT), Vector2(rightPaddlePosition.x + constants::PADDLE_WIDTH, rightPaddlePosition.y + constants::PADDLE_HEIGHT) }
  };

  const bool collidingLeft = currentPosition.x < leftPaddleCollisionMatrix[0][1].x && currentPosition.x > leftPaddleCollisionMatrix[0][0].x && currentPosition.y > leftPaddleCollisionMatrix[0][0].y && currentPosition.y < leftPaddleCollisionMatrix[1][0].y;
  const bool collidingRight = currentPosition.x < rightPaddleCollisionMatrix[0][1].x && currentPosition.x > rightPaddleCollisionMatrix[0][0].x && currentPosition.y > rightPaddleCollisionMatrix[0][0].y && currentPosition.y < rightPaddleCollisionMatrix[1][0].y;

  if (collidingLeft) {
    Vector2 leftMiddle = Vector2(leftPaddlePosition.x + constants::PADDLE_WIDTH / 2, leftPaddlePosition.y + constants::PADDLE_HEIGHT / 2);

    float dx = currentPosition.x - leftMiddle.x;
    float dy = currentPosition.y - leftMiddle.y;
    float length = sqrtf(dx * dx + dy * dy);

    ++extraSpeed;
    currentDirection = Vector2(constants::BALL_SPEED + extraSpeed, (dy / length) * (constants::BALL_SPEED + extraSpeed));
    return;
  } else if (collidingRight) {
    Vector2 rightMiddle = Vector2(rightPaddlePosition.x + constants::PADDLE_WIDTH / 2, rightPaddlePosition.y + constants::PADDLE_HEIGHT / 2);

    float dx = currentPosition.x - rightMiddle.x;
    float dy = currentPosition.y - rightMiddle.y;
    float length = sqrtf(dx * dx + dy * dy);

    ++extraSpeed;
    currentDirection = Vector2(-constants::BALL_SPEED - extraSpeed, (dy / length) * (constants::BALL_SPEED + extraSpeed));
    return;
  }

  if (currentPosition.y < constants::PADDING || currentPosition.y > constants::WINDOW_HEIGHT - constants::PADDING) {
    currentDirection.y = -currentDirection.y;
  }

  const bool infringingLeft = currentPosition.x < leftPaddleCollisionMatrix[0][0].x;
  const bool infringingRight = currentPosition.x > rightPaddleCollisionMatrix[0][1].x;

  if (infringingLeft || infringingRight) {
    if (infringingLeft) { Game::GameInstance.IncrementRightScore(); }
    else if (infringingRight) { Game::GameInstance.IncrementLeftScore(); }

    extraSpeed = 0;
    currentPosition = Vector2(constants::WINDOW_WIDTH / 2, constants::WINDOW_HEIGHT / 2);
    currentDirection = currentDirection.x > 0 ? Vector2(-constants::BALL_SPEED, 0) : Vector2(constants::BALL_SPEED, 0);
  }
}

void Ball::Render() {
  DrawCircleV(currentPosition, constants::BALL_RADIUS * 2, WHITE);
}

void Ball::Awake() {
  std::cout << "Initializing ball...\n";
  currentPosition = Vector2(constants::WINDOW_WIDTH / 2, constants::WINDOW_HEIGHT / 2);
  currentDirection = Vector2(constants::BALL_SPEED + extraSpeed, 0);
}
