#define GAME_H
#ifdef  GAME_H

#include "manageScore.h"
#include "ball.h"
#include "paddle.h"
#include "brick.h"

class Game{
private:
      Brick* brick;
      RecordScore* recordScore;
      ManageScore* manageScore;
      Ball* ball;
      Paddle* paddle;
      int score, width, height;
      short health;
      bool isRunning;
      int lastScoreForSpeed;
      std::string playerName;

      void handleInput();
      void update();
      void render();
      void checkCollisions();
      void showMenu();
      int getMenuChoice();
      void getNamePlayer();

public:
      Game(int width, int height);
      ~Game();

      void run();
      void gameOver();
};

#endif