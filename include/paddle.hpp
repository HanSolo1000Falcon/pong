#ifndef pong_paddle
#define pong_paddle

#include <utility>

#include "raylib.h"

class Paddle {
  private:
    const Vector2 startPosition;
    const KeyboardKey upBind, downBind;

    Vector2 currentPosition;

  public:
    Paddle(Vector2 startPosition, KeyboardKey upBind, KeyboardKey downBind) : startPosition(std::move(startPosition)), upBind(std::move(upBind)), downBind(std::move(downBind)) { }

    Vector2 Position();

    void Tick(const float &frameDelta);
    void Render();
    void Awake();
};

#endif
