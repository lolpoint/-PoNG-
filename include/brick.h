#define BRICK_H
#ifdef  BRICK_H

#include <string>
#include <vector>
#include <random>
#include <chrono>

class Brick{
private:
      int width, height;
      bool isBrick;
      int color;
      std::string block;
      std::vector <std::string>arrayBlock;

      void makeArray();
      bool destroy(int);
public:
      Brick(int, int);
      ~Brick();

      void setterHeight(int);
      void setterWidth(int);
      int getterWidth();
      int getterHeight();

      void draw()const;
      bool hasBrick(int, int)const;
      bool removeBrick(int, int);
      int getRemainingBricks()const;
};

#endif