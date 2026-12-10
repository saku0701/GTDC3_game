/*
ディスプレイマネージャー
表示関数を条件に応じて呼び出す
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <LiquidCrystal_I2C.h>

#include "GameManager.h"

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define TEXTSIZE_SMALL 1
#define TEXTSIZE_MIDDLE 2
#define TEXTSIZE_BIG 3

// I2Cアドレス
#define OLED_I2C_ADDRESS  0x3C
#define LCD_I2C_ADDRESS   0x27

#define LCD_COLUMNS 16
#define LCD_ROWS 2



// I2Cデバイス応答確認
static bool isI2cDeviceConnected(uint8_t deviceAddress);

// ディスプレイ初期化
bool initDisplay();

// 画面表示
void updateDisplay(
    GameState currentState, 
    MenuState currentMenuState, 
    MiniGameType currentGame, 
    int menuIndex, 
    Difficulty difficulty, 
    int targetGameCount, 
    GameSpeed currentSpeed, 
    int count, 
    char* instruction,
    ButtonType targetButton, //追加
    ButtonType targetButtonInOrder[], //追加
    int targetDistance, //追加
    int currentDistance, //追加
    int targetAngle, //追加
    int currentAngle,
    int targetRotateCount,
    int completedCount,
    int percent,
    int currentGameCount,
    unsigned long elapsed,
    unsigned long limit
    );