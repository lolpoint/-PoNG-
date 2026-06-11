#define BALL_h
#ifdef  BALL_h

class Ball{
private:
      int x, y, velX, velY;
      char shape;

public:
      Ball(int x, int y);


      int getX() const;
      int getY() const;
      int getVelX() const;
      int getVelY() const;
    
      void setX(int newX);
      void setY(int newY);
      void setVelX(int newVelX);
      void setVelY(int newVelY);
    
      void move();
      void bounceX();
      void bounceY();
      void draw() const;
    
      void resetDefault(int, int);
};

#endif