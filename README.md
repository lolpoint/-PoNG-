## 📝 معرفی
یک بازی کامل توپ با قابلیت‌های پیشرفته شامل دیوار آجری، سیستم امتیازدهی، ذخیره رکوردها و منوی کامل.

## ✨ ویژگی‌ها
- 🏓 **راکت متحرک** - حرکت با کلیدهای A و D
- 🧱 **دیوار آجری** - آجر با چیدمان تصادفی
- 💚 **سیستم جان** - ۳ جان برای بازی
- 🏆 **امتیازدهی** - امتیاز هر آجر -10- امتیاز برای هر برخورد با راکت -1- امتیاز.
- 📊 **ذخیره رکورد** - ذخیره خودکار با اسم بازیکن
- 🔊 **صدای برخورد** - افکت صوتی با Beep
- ⚡ **افزایش سرعت** - هر ۱۰ امتیاز، سرعت توپ بیشتر می‌شه
- 🎮 **منوی کامل** - شروع، راهنما، رکوردها، خروج

## 🚀 نحوه اجرا



### با Makefile (پیشنهادی)
```powershell```
- mingw32-make help        

### با build.bat
```cmd || powershell```
- ./build.bat

### با run code manual
```cmd```
- g++ -std=c++17 ball.cpp game.cpp paddle.cpp main.cpp utils.cpp -manageScore.cpp recordScoreByName.cpp brick.cpp -o main.exe -lwinmm

# pongOnePerson-game/
- ├── include/------------------/* فایل‌های هدر 
- │   ├── ball.h
- │   ├── paddle.h
- │   ├── brick.h
- │   ├── game.h
- │   ├── utils.h
- │   ├── recordScore.h
- │   └── manageScore.h
- ├── src/----------------------/*فایل‌های منبع
- │   ├── main.cpp
- │   ├── ball.cpp
- │   ├── paddle.cpp
- │   ├── brick.cpp
- │   ├── game.cpp
- │   ├── utils.cpp
- │   ├── recordScore.cpp----- -/* ساختار داده 
- │   ├── manageScore.cpp-------/* فایل‌های داده 
- │   └── data.txt--------------/* برای ذخیره رکوردها
- │
- ├── image-1.png
- ├── build.bat   
- ├── Makefile
- └── README.md-----------------/* مستندات 

![Game play](image-1.png)