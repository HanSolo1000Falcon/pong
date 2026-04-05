#ifndef pong_paddle
#define pong_paddle

#include <utility>

#include "raylib.h"

class Paddle {
  private:
    const Vector2 startPosition;
    const KeyboardKey upBind, downBind;
    const bool bot;

    Vector2 currentPosition;

    float timeSinceLastMovement; // Bot only!
    int botMovementIndex; // 0 = Stagnant, 1 = Up, 2 = Down

  public:
    Paddle(Vector2 startPosition, KeyboardKey upBind, KeyboardKey downBind, bool bot) : startPosition(std::move(startPosition)), upBind(std::move(upBind)), downBind(std::move(downBind)), bot(std::move(bot)) { }

    Vector2 Position();

    void Tick(const float &frameDelta, const Vector2 &ballPosition);
    void Render();
    void Awake();
};

#endif
