#define PADDLE_H
#ifdef  PADDLE_H

class Paddle{
private:
      int x, y, width;
      char symbol;

public:
      Paddle(int x, int y, int width);

      void moveLeft();
      void moveRight();
      void draw() const;
      void erase() const;

      int getterX() const;
      int getterWidth() const;
      void setterX(int);
      void setterWidth(int);

};

#endif