#include <iostream>
#include <conio.h>
#include "..\include\paddle.h"
#include "..\include\utils.h"

Paddle::Paddle(int x, int y, int width){
      setterX(x);
      this->y = y;
      setterWidth(width);
      symbol = '#';
}

void Paddle::moveLeft(){ x -= 3; }
void Paddle::moveRight(){ x += 3; }
void Paddle::draw() const{
      gotoXY(x, y);
      for(int i = 0; i < width; i++){
            std::cout << symbol;
      }
}

void Paddle::erase() const{
      gotoXY(x, y);
      for(int i = 0; i < width; i++){
            std::cout << " ";
      }
}

int Paddle::getterX() const{ return x; }
int Paddle::getterWidth() const{ return width; }
void Paddle::setterX(int x){ this->x = x; }
void Paddle::setterWidth(int width){ this->width = width; }