#ifndef GAME_H
#define GAME_H

#include "constants.h"
#include "config.h"
#include "board.h"
#include "tetromino.h"
#include "renderer.h"
#include "logger.h"
#include <SDL2/SDL.h>

enum class GameState {
    Playing,
    Paused,
    GameOver,
    ClearingLines
};

class Game {
public:
    Game();
    ~Game();
    
    bool init();
    void run();
    void cleanup();
    
    // 公开接口用于 Emscripten 主循环
    void tick();
    bool isRunning() const { return running_; }

private:
    // 游戏循环
    void handleEvents();
    void update(Uint32 deltaTime);
    void render();
    
    // 游戏逻辑
    void spawnNewPiece();
    void moveLeft();
    void moveRight();
    void moveDown();
    void hardDrop();
    void rotatePiece();
    void lockPiece();
    void checkLines();
    void updateScore(int linesCleared);
    void updateLevel();
    void restart();
    void toggleDifficulty();
    
    // 输入验证
    bool validateMove(int dx, int dy) const;
    bool validateRotation() const;
    
    // SDL 组件
    SDL_Window* window_;
    
    // 渲染器
    Renderer renderer_;
    
    // 游戏状态
    GameState state_;
    Board board_;
    Tetromino currentPiece_;
    Tetromino nextPiece_;
    Tetromino secondNextPiece_;
    
    // 计时器
    Uint32 lastDropTime_;
    Uint32 dropInterval_;
    Uint32 clearAnimTimer_;
    int clearAnimFrame_;
    Uint32 lastTickTime_;
    
    // 游戏数据
    int score_;
    int level_;
    int linesCleared_;
    int linesPendingClear_;
    
    // 输入防抖
    Uint32 lastMoveTime_;
    Uint32 lastRotateTime_;
    static constexpr Uint32 MOVE_DELAY = 100;
    static constexpr Uint32 ROTATE_DELAY = 150;
    
    // 运行标志
    bool running_;
};

#endif // GAME_H
