#ifndef pong_ball
#define pong_ball

#include "raylib.h"

class Ball {
  private:
    Vector2 currentPosition, currentDirection;

    int extraSpeed = 0;

  public:
    Vector2 Position();

    void Tick(const float &frameDelta, Vector2 leftPaddlePosition, Vector2 rightPaddlePosition);
    void Render();
    void Awake();
};

#endif
