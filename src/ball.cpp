#include <iostream>
#include <conio.h>
#include "..\include\ball.h"
#include "..\include\utils.h"

Ball::Ball(int x, int y){
      setX(x);
      setY(y);
      setVelX(-1);
      setVelY(-1);
      shape = 'o';
}

int Ball::getX() const{ return x; }
int Ball::getY() const{ return y; }
int Ball::getVelX() const{ return velX; }
int Ball::getVelY() const{ return velY;}
    
void Ball::setX(int x){ this->x = x; }
void Ball::setY(int y){ this->y = y; }
void Ball::setVelX(int velX){ 
      if(velX == 0) {
            throw std::runtime_error("Velocity X cannot be zero!");
      }
      this->velX = velX; 
}
void Ball::setVelY(int velY){ 
      if(velY == 0) {
            throw std::runtime_error("Velocity Y cannot be zero!");
      }
      this->velY = velY;
}
    
void Ball::move(){
      x += velX;
      y += velY;
}
void Ball::bounceX(){ velX = -velX; }
void Ball::bounceY(){ velY = -velY; }
void Ball::draw() const{
      gotoXY(x, y);
      std::cout << shape;
}
    
void Ball::resetDefault(int x, int y){
      this->x = x;
      this->y = y;
      velX = 1;
      velY = -1;
}
