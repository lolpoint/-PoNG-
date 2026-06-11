#include "..\include\brick.h"
#include "..\include\utils.h"
#include <iostream>
#include <conio.h>

Brick::Brick(int height, int width){
      setterHeight(height);
      setterWidth(width);
      color = 15;
      block = "[]";
      makeArray();
}
Brick::~Brick(){}

void Brick::setterHeight(int height){ 
      this->height = height;
      if(this->height <= 3){
            throw std::runtime_error("this height value can't make brick inside them...");
      } 
}
void Brick::setterWidth(int width){ 
      this->width = width; 
      if(this->width <= 2){
            throw std::runtime_error("this width value can't make brick inside them...");
      }
}

int Brick::getterWidth(){ return width; }
int Brick::getterHeight(){ return height; }

void Brick::makeArray(){
      std::mt19937 pesudo{static_cast<unsigned int>(std::chrono::steady_clock::now().time_since_epoch().count())};
      std::uniform_int_distribution hasTrueFalse {0, 1}; 

      arrayBlock.clear();

      for(int i = 0; i < height; i++){
            for(int j = 0; j < width; j++){
                  isBrick = hasTrueFalse(pesudo);
                  if(isBrick){
                        arrayBlock.push_back(block);
                  }else{
                        arrayBlock.push_back("  ");
                  }
            }
      }
}

void Brick::draw()const{
      std::mt19937 pesudo{static_cast<unsigned int>(std::chrono::steady_clock::now().time_since_epoch().count())};
      std::uniform_int_distribution hasColor {1, 15};
      HANDLE Hconsole = GetStdHandle(STD_OUTPUT_HANDLE);
      SetConsoleTextAttribute(Hconsole, hasColor(pesudo));

      int index = 0;
      for(int i = 0; i < height; i++) {
            gotoXY(2, i + 3);
            for(int j = 0; j < width; j++) {
                  std::cout << arrayBlock[index];
                  index++;
            }
      }
}

bool Brick::destroy(int index){
      if(index >= 0 && index < (int)arrayBlock.size()){
            arrayBlock[index] = "  ";
            return true;
      }
      return false;
}

bool Brick::hasBrick(int x, int y)const{
      int brickX = (x-2)/2;
      int brickY = y-3;

      if(brickX < 0 || brickX >= width || brickY < 0 || brickY >= height){
            return false;
      }

      int index = brickY * width + brickX;
      if(index >= 0 && index < (int)arrayBlock.size()){
            return arrayBlock[index] == block;
      }
      return false;
}

bool Brick::removeBrick(int x, int y){
      int brickX = (x-2)/2;
      int brickY = y-3;

      if(brickX < 0 || brickX >= width || brickY < 0 || brickY >= height){
            return false;
      }

      int index = brickY * width + brickX;
      if(destroy(index)) return true;
      return false;
}

int Brick::getRemainingBricks()const{
      int count = 0;
      for(const auto& b : arrayBlock) {
            if(b == block) {
                  count++;
            }
      }
      return count;
}