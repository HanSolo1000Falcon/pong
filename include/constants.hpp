#ifndef pong_constants
#define pong_constants

#include "raylib.h"

namespace constants {
  constexpr int PADDLE_HEIGHT = 60;
  constexpr int PADDLE_WIDTH = 10;
  constexpr int PADDLE_SPEED = 500;
  const Vector2 PADDLE_TRANSFORM = Vector2(PADDLE_WIDTH, PADDLE_HEIGHT);

  constexpr int WINDOW_HEIGHT = 600;
  constexpr int WINDOW_WIDTH = 800;

  constexpr int BALL_RADIUS = 5;
  constexpr int BALL_SPEED = 200;

  constexpr int PADDING = 10;
};

#endif
