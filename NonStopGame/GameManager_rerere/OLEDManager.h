/*
OLEDディスプレイマネージャー
OLEDディスプレイへの表示関数を持つ
*/
#ifndef OLED_MANAGER_H
#define OLED_MANAGER_H

#include "GameManager.h"
#include "DisplayManager.h"

#define TEXT_SHOW_TIME 2000

// oled制御変数
extern Adafruit_SSD1306 oled;

// メニュー表示
void showMenuScreen(int menuIndex);

// 難易度選択画面を表示する
void showDifficultyMenu(Difficulty difficulty);

// ゲーム数選択画面を表示する
void showGameCountMenu(int gameCount);

// スピード選択画面を表示する
void showSpeedMenu(int currentSpeed);

// カウントダウン表示
void showCountdown(int count);

// ミニゲーム指示表示
void showInstruction(const char* instruction);

// ミニゲーム成功画面表示
void showSuccess();

// ゲームクリア表示
void showGameClear();

// ミニゲーム失敗画面表示
void showFailed();

// ボタン押下ゲーム画面表示
void showPushGame(ButtonType targetButton, Difficulty difficulty);

// ボタン指定順押下ゲーム画面表示
void showPushInOrderGame(ButtonType targetButton[], Difficulty difficulty);

// ジョイスティック傾倒ゲーム表示
void showJoystickDownGame(int targetAngle, int currentAngle);

// ジョイスティック回転表示
void showJoystickRotateGame(int targetCount, int completedCount, int percent);

// 距離維持ゲーム画面表示
void showDistanceGame(int targetDistance, int currentDistance);

#endif