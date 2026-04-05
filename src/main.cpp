#include "raylib.h"
#include "constants.hpp"
#include "game.hpp"

int main() {
  InitWindow(constants::WINDOW_WIDTH, constants::WINDOW_HEIGHT, "Pong");
  SetTargetFPS(60);

  bool bot = false;

  while (!WindowShouldClose()) {
    if (IsKeyPressed(KEY_DOWN)) {
      bot = true;
    } else if (IsKeyPressed(KEY_UP)) {
      bot = false;
    }

    if (IsKeyPressed(KEY_ENTER)) {
      break;
    }

    BeginDrawing();
    ClearBackground(BLACK);

    const int fontSize = 80;

    const char *mainText = "Pong";
    const int mainTextWidth = MeasureText(mainText, fontSize);
    DrawText(mainText, constants::WINDOW_WIDTH / 2 - mainTextWidth / 2, fontSize, fontSize, WHITE);

    DrawRectangle(constants::WINDOW_WIDTH / 2 - 175, fontSize * 3, 350, fontSize + 10, bot ? GRAY : WHITE);
    DrawRectangle(constants::WINDOW_WIDTH / 2 - 175, fontSize * 5, 350, fontSize + 10, bot ? WHITE : GRAY);

    const char *topText = "2 Player";
    const int topTextWidth = MeasureText(topText, fontSize);
    DrawText(topText, constants::WINDOW_WIDTH / 2 - topTextWidth / 2, fontSize * 3, fontSize, BLACK);

    const char *bottomText = "1 Player";
    const int bottomTextWidth = MeasureText(bottomText, fontSize);
    DrawText(bottomText, constants::WINDOW_WIDTH / 2 - bottomTextWidth / 2, fontSize * 5, fontSize, BLACK);

    EndDrawing();
  }

  Game();
  Game::GameInstance.Run(bot);
  return 0;
}
