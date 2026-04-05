#ifndef pong_ball
#define pong_ball

#include "raylib.h"

class Ball {
  private:
    Vector2 currentPosition, currentDirection;
    
  public:
    void Tick(const float &frameDelta, Vector2 leftPaddlePosition, Vector2 rightPaddlePosition);
    void Render();
    void Awake();
};

#endif
