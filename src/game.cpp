#include <iostream>
#include <conio.h>
#include "..\include\game.h"
#include "..\include\utils.h"


Game::Game(int width, int height){
      this-> width = width;
      this-> height = height;
      ball = new Ball(width/2+4, height/2+2);
      paddle = new Paddle(width/2-2, height-1, 5);
      recordScore = new RecordScore("", 0);
      manageScore = new ManageScore();
      brick = new Brick(height/3, width/2-2);
      health = 3;
      score = 0;
      isRunning = true;
      lastScoreForSpeed = 0;
      playerName = "";
}
Game::~Game(){
      delete ball;
      delete paddle;
      delete recordScore;
      delete manageScore;
      delete brick;
}

void Game::gameOver(){
      system("cls");
      gotoXY(width/2 - 5, height/2);
      std::cout << "GAME OVER!";
      gotoXY(width/2 - 8, height/2 + 1);
      std::cout << "Final Score: " << score;
      gotoXY(width/2 - 10, height/2 + 2);

      try {
            gotoXY(width/2 - 10, height/2 + 1);
            std::cout << "Score saved temporarily!";
      }
      catch(const std::exception& e) {
            gotoXY(0, height/2 + 5);
            std::cout << "Error: " << e.what();
      }

      manageScore->loadFromFile(manageScore->getterFileName());
      recordScore->setterScore(score);
      manageScore->addScoreWithName(*recordScore);
      manageScore->sortByScore(false);
      recordScore->display();

      gotoXY(width/2 - 12, height/2 + 2);
      std::cout << "Press any key to exit...";
      _getch();
}

void Game::showMenu(){
      system("cls");
      gotoXY(width/2 - 10, height/2 - 2);
      std::cout << "=== PONG GAME ===";
      gotoXY(width/2 - 12, height/2);
      std::cout << "1. Start Game";
      gotoXY(width/2 - 12, height/2 + 2);
      std::cout << "2. How to Play";
      gotoXY(width/2 - 12, height/2 + 4);
      std::cout << "3. Show records";
      gotoXY(width/2 - 12, height/2 + 6);
      std::cout << "4. Exit";
      gotoXY(width/2 - 12, height/2 + 8);
      std::cout << "Use 1, 2, 3, 4 to select";
}

int Game::getMenuChoice(){
      while(true) {
            if(_kbhit()) {
                  char key = _getch();
                  if(key == '1') return 1;
                  if(key == '2') return 2;
                  if(key == '3') return 3;
                  if(key == '4') return 4;
            }
            Sleep(50);
    }
}

void Game::getNamePlayer(){
      system("cls");
      gotoXY(width/2, height/2);
      std::cout << "Enter your name or nickname for save record..."; std::getline(std::cin, playerName);
      recordScore->setterPlayerName(playerName);
      if(playerName == "") {
            playerName = "Lolpoint";
            recordScore->setterPlayerName(playerName);
      }
}

void Game::run(){
      hideCursor();
      showMenu();
      int choice = getMenuChoice();

      if(choice == 4) {
            system("cls");
            std::cout << "Goodbye!";
            return;
      }

      if(choice == 3) {
            system("cls");
            manageScore->showTopTenScoreRecord();
            gotoXY(0, 25);
            std::cout << "Press any key to return to menu...";
            _getch();
            run(); 
            return;
      }
    
      if(choice == 2) {
            system("cls");
            gotoXY(width/2 - 15, height/2 - 2);
            std::cout << "HOW TO PLAY:";
            gotoXY(width/2 - 18, height/2);
            std::cout << "A/D or a/d: Move paddle left/right";
            gotoXY(width/2 - 15, height/2 + 1);
            std::cout << "ESC: Exit game";
            gotoXY(width/2 - 18, height/2 + 2);
            std::cout << "Hit the ball with paddle to score!";
            gotoXY(width/2 - 15, height/2 + 4);
            std::cout << "Press any key to start...";
            _getch();
      }
      
      if(choice == 1) {
            getNamePlayer();

            while(isRunning){
                  handleInput();
                  update();
                  checkCollisions();
                  render();
                  Sleep(30);
            }

            gameOver();
      }
}

void Game::handleInput(){
      if(_kbhit()){
            char key = _getch();
            if(key == 'd' || key == 'D'){
                  paddle->moveRight();

                  if(paddle->getterX() > width - paddle->getterWidth()) {
                        paddle->setterX(width - paddle->getterWidth());
                  }
            }
            else if(key == 'a' || key == 'A'){
                  paddle->moveLeft();

                  if(paddle->getterX() < 1) {
                        paddle->setterX(1);
                  }
            }
            else if(key == 27) {  
                  isRunning = false;
            }
            
      }
}

void Game::update(){
      ball->move();
}

void Game::render(){
      HANDLE Hconsole = GetStdHandle(STD_OUTPUT_HANDLE);
      system("cls");

      if(ball == nullptr || paddle == nullptr) {
            gotoXY(0, 0);
            std::cout << "ERROR: ball or paddle is null!";
            return;
      }

      gotoXY(width + 2, 5);
      std::cout << "Ball pos: (" << ball->getX() << "," << ball->getY() << ")";
      gotoXY(width + 2, 6);
      std::cout << "Ball vel: (" << ball->getVelX() << "," << ball->getVelY() << ")";

      brick->draw();
      SetConsoleTextAttribute(Hconsole, 7);

      for(int w = 0; w < width; w++){
            gotoXY(w, 0);
            std::cout << "#";
            gotoXY(w, height);
            std::cout << "#";
      }
      for(int h = 0; h < height; h++){
            gotoXY(0, h);
            std::cout << "#";
            gotoXY(width, h);
            std::cout << "#";
      }

      gotoXY(width + 2, 2);
      std::cout << "Score: " << score;
      gotoXY(width + 2, 3);
      std::cout << "Health: " << health;
      gotoXY(width + 2, 4);
      std::cout << "Player: " << playerName;

      SetConsoleTextAttribute(Hconsole, 12);
      paddle->draw();
      SetConsoleTextAttribute(Hconsole, 10);
      ball->draw();
      SetConsoleTextAttribute(Hconsole, 7);
}

void Game::checkCollisions(){
      if(ball->getX() <= 1) {   
            Beep(300, 30);        
            ball->setX(2);                
            ball->bounceX();              
      }
      else if(ball->getX() >= width-1) {
            Beep(300, 30);
            ball->setX(width-2);           
            ball->bounceX();               
      }
 
      if(ball->getY() <= 1) {           
            Beep(300, 30);
            ball->setY(2);                 
            ball->bounceY();               
      }

      if(ball->getY() == height-1
      && ball->getX() >= paddle->getterX()
      && ball->getX() < paddle->getterX() + paddle->getterWidth()){

            Beep(500, 50);
            ball->bounceY();
            int hitPos = ball->getX() - paddle->getterX();
            int offset = hitPos - paddle->getterWidth() / 2;
            int ballVelX = ball->getVelX() + offset / 3;
            
            if(ballVelX > 2)  ballVelX = 2;
            if(ballVelX < -2) ballVelX = -2;
            ball->setVelX(ballVelX);

            score++;

      }

      if(ball->getY() >= height){
            Beep(200, 200);
            health--;
            if(health > 0){
                  ball->setX(width/2+6);
                  ball->setY(height/2+2);
                  ball->setVelY(1);
                  ball->setVelX(-1);
                  paddle->setterX(width/2 - paddle->getterWidth()/2);
                  Sleep(500);
            }else{
                  isRunning = false;
            }
      }


      if(brick->hasBrick(ball->getX(), ball->getY())){
            brick->removeBrick(ball->getX(), ball->getY());

            int brickBottomY = 3 + brick->getterHeight(); 
            if(ball->getY() <= brickBottomY && ball->getVelY() < 0){
                  ball->setVelY(1);
            }else if(ball->getY() >= brickBottomY && ball->getVelY() > 0){
                  ball->setVelY(-1);
            }

            Beep(100, 50);

            ball->bounceX();
            ball->bounceY();
            score += 10;

            if(brick->getRemainingBricks() == 0){
                  brick->draw();
            }
      }

      if(score >= 50 && score / 50 > lastScoreForSpeed){
            lastScoreForSpeed = score / 50;
            double newVelY = ball->getVelY() - 0.3;
            if(newVelY >= -20){
                  ball->setVelY(newVelY);
            }

            int oldX = ball->getX();
            int oldY = ball->getY();
            gotoXY(width/2 - 5, height/2);
            std::cout << "LEVEL UP!";
            Sleep(500);
            gotoXY(width/2 - 5, height/2);
            std::cout << "         ";
      }
}