#include "..\include\recordScoreByName.h"
#include <iostream>
#include <fstream>

RecordScore::RecordScore(std::string playerName, int score){
      setterPlayerName(playerName);
      setterScore(score);
}

int RecordScore::getterScore()const{ return score; }
std::string RecordScore::getterPlaterName()const{ return playerName; }

void RecordScore::setterPlayerName(std::string playerName){
      try{
            this->playerName = playerName;
            if(this->playerName == ""){
                  throw std::runtime_error("have't name for save record...");
            }
      }catch(const std::exception& e){
            std::cerr << "Error: " << e.what() << '\n';
      }
}

void RecordScore::setterScore(int score){
      try{
            this->score = score;
            if(this->score <= 0){
                  throw std::runtime_error("have't score for save record...");
            }
      }catch(const std::exception& e){
            std::cerr << "Error: " << e.what() << '\n';
      }
}

void RecordScore::display(){
      toFileScore();
}

std::string RecordScore::toFileScore()const{

    std::string scoreStr = std::to_string(score);
    int totalLength = 25 - playerName.length() - scoreStr.length();
    if(totalLength < 0) totalLength = 1;
    std::string underLine(totalLength, '-');

    return playerName + underLine + scoreStr;
}