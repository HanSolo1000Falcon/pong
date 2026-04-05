#ifndef pong_game
#define pong_game

class Game {
  private:
    int leftScore, rightScore;

  public:
    static Game GameInstance;

    Game();

    void IncrementLeftScore();
    void IncrementRightScore();

    int GetLeftScore();
    int GetRightScore();

    void Run(const bool &bot);
};

#endif
