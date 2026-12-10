#include "GameManager.h"
#include "MiniGameManager.h"
#include "MenuManager.h"
#include "DisplayManager.h"
#include "InputManager.h"
#include "BaseMiniGame.h"



/*グローバル変数*/
// 全体状態管理
GameState currentState = MENU_INIT;

// メニュー状態管理
MenuState currentMenuState = MENU_MAIN;
MainMenuItem menuIndex = MENU_ITEM_EDIT;

// GameManagerへ通知する開始要求
bool startRequested = false;

// ゲーム設定
MiniGameType currentGame = GAME_PUSH;
Difficulty currentDifficulty = NORMAL;
GameSpeed currentSpeed = SPEED_NORMAL;
int currentGameCount = 0;

// 実行予定のゲーム数を保持する
int targetGameCount = 5;

// カウントダウン用変数
int countDown = 3;

// ミニゲーム成功失敗フラグ
bool successFlag = false;
bool failedFlag = false;
unsigned long startTime = 0;
bool timeUpFlag = false;

// 時間制限
unsigned long timeLimit = 0;

// ========================================
// ボタン状態
// ========================================
// 現在の入力状態
bool leftPressed = false;
bool centerPressed = false;
bool rightPressed = false;

// 前回の入力状態
bool previousLeftPressed = false;
bool previousCenterPressed = false;
bool previousRightPressed = false;

// LCDの前回表示値
// 前回表示した現在ゲーム番号
int previousCurrentGame = -1;

// 前回表示した全ゲーム数
int previousTotalGame = -1;

// 前回表示した残り時間バーの長さ
int previousRemainingBar = -1;

// 押下開始状態
bool leftTriggered = false;
bool centerTriggered = false;
bool rightTriggered = false;

// ========================================
// ジョイスティック状態
// ========================================
int joystickX = 0;
int joystickY = 0;

// ========================================
// 測距センサ状態
// ========================================
float currentDistanceCm = DISTANCE_ERROR_VALUE;
unsigned long lastDistanceUpdateTime = 0;

// 長押し対策
bool prevLeftPressed = false;
bool prevCenterPressed = false;
bool prevRightPressed = false;

// PUSHゲームのボタン抽選用
ButtonType targetButton;

// PUSH＿INODERゲームのボタン順抽選
int currentIndex = 0; // 今が何番目か
int targetCount = 3; // 何回押すか
ButtonType targetOrder[PUSH_ORDER_MAX_COUNT] = {BUTTON_CENTER};

// JOYSTICK_DOWNゲーム用
int targetAngle = 0;
int angleTolerance = 0;
bool joystickJudged = false;

// DISTANCEゲーム用
int targetDistance = 10;
int distanceTolerance = 10;
unsigned long requiredHoldTime = 3;
unsigned long accumulatedHoldTime = 0;
unsigned long lastUpdateTime = 0;
// float currentDistanceCm;

// JOYSTICK_ROTATEゲーム用
int targetRotateCount = 5;
int completedRotateCount = 0;
float currentRotateProgress = 0;
bool rotateInit = false;
int currentAngle = 0;
float lastRotateAngle = 0;
float accumulatedRotateAngle = 0;


// ゲーム指示
char instruction[32] = "\0";



void setup(){
    Serial.begin(115200);
    randomSeed(micros());
    initInputManager();
    initDisplay();
    initMenu();
}

void loop(){
    updateDisplay(
        currentState,
        currentMenuState,
        currentGame,
        menuIndex,
        currentDifficulty,
        targetGameCount,
        currentSpeed,
        countDown,
        instruction,
        targetButton,
        targetOrder,
        targetDistance,
        currentDistanceCm,
        targetAngle,
        currentAngle,
        targetRotateCount,
        completedRotateCount,
        currentRotateProgress,
        currentGameCount,
        millis() - startTime, // 経過時間(elapsed扱い)
        timeLimit
        );
// void updateDisplay(
//     GameState currentState, 
//     MenuState currentMenuState, 
//     MiniGameType currentGame, 
//     int menuIndex, 
//     Difficulty difficulty, 
//     int targetGameCount, 
//     GameSpeed currentSpeed, 
//     int count, 
//     char* instruction,
//     ButtonType targetButton, //追加
//     ButtonType targetButtonInOrder[], //追加
//     int targetDistance, //追加
//     int currentDistance, //追加
//     int targetAngle, //追加
//     int currentAngle,
//     int targetRotateCount,
//     int completedCount,
//     int percent,
//     int currentGameCount,
//     unsigned long elapsed,
//     unsigned long limit
//     )

    updateInputManager();

    switch (currentState)
    {
        case MENU_INIT: // メニュー初期化
            initMenu();
            currentState = MENU;
            break;
            
        case MENU: //メニュー
            updateMenu();
            if (startRequested == true)
            {
                currentState = STATE_COUNTDOWN;
            }            
            break;

        case STATE_COUNTDOWN: // カウントダウン表示
            currentState = GAME_INIT;
            break;

        case GAME_INIT: // ゲーム開始時の初期化
            startMiniGame(currentGame, currentDifficulty, currentSpeed);
            currentState = STATE_Instruction;
            // 動作確認用
            Serial.print("state: GAME_INIT");
            // delay(500);
            break;

        case STATE_Instruction: // ゲーム指示表示
            currentState = STATE_MINIGAME;
            startTime = millis();
            break;

        case STATE_MINIGAME:
            updateMiniGame();
            if(successFlag == true)
            {
                currentGameCount++;
                currentState = STATE_SUCCESS;
            }
            else if (failedFlag == true || timeUpFlag == true)
            {
                currentState = STATE_GAMEOVER;
            }
            else
            {
                
            }
            break;

        case STATE_SUCCESS:
            Serial.println("STATE_SUCCESS");
            if (currentGameCount >= targetGameCount)
            {
                currentState = STATE_GAMECLEAR;
            }
            else
            { 
                currentState = GAME_INIT;
            }
            break;

        case STATE_GAMECLEAR:
            currentState = MENU_INIT;
            break;
            
        case STATE_GAMEOVER:
            currentState = MENU_INIT;
            break;

        default:
            break;
    }
    
}