#include "game.h"
#include <cstdio>
#include <cstring>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

Game::Game() 
    : window_(nullptr)
    , state_(GameState::Playing)
    , lastDropTime_(0)
    , dropInterval_(CONFIG.baseDropInterval)
    , clearAnimTimer_(0)
    , clearAnimFrame_(0)
    , lastTickTime_(0)
    , score_(0)
    , level_(1)
    , linesCleared_(0)
    , linesPendingClear_(0)
    , lastMoveTime_(0)
    , lastRotateTime_(0)
    , running_(true)
{
    LOG_DEBUG("Game instance created");
}

Game::~Game() {
    cleanup();
    LOG_DEBUG("Game instance destroyed");
}

bool Game::init() {
    LOG_INFO("Initializing game...");
    
    // 初始化 SDL
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) < 0) {
        LOG_ERROR("SDL initialization failed: %s", SDL_GetError());
        return false;
    }
    LOG_INFO("SDL initialized successfully");
    
    // 创建窗口
    const auto& cfg = CONFIG;
    window_ = SDL_CreateWindow(
        "Tetris - Classic Block Game",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        cfg.windowWidth, cfg.windowHeight,
        SDL_WINDOW_SHOWN
    );
    
    if (!window_) {
        LOG_ERROR("Window creation failed: %s", SDL_GetError());
        return false;
    }
    LOG_INFO("Window created: %dx%d", cfg.windowWidth, cfg.windowHeight);
    
    // 初始化渲染器
    if (!renderer_.init(window_)) {
        LOG_ERROR("Renderer initialization failed");
        return false;
    }
    
    // 尝试加载字体 (可选)
#ifdef USE_SDL_TTF
    renderer_.loadFont("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", 12);
    renderer_.loadFont("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", 14);
    renderer_.loadFont("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", 16);
    renderer_.loadFont("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", 20);
    renderer_.loadFont("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", 24);
    renderer_.loadFont("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", 28);
#endif
    
    // 初始化游戏状态
    currentPiece_.randomize();
    nextPiece_.randomize();
    secondNextPiece_.randomize();
    lastDropTime_ = SDL_GetTicks();
    lastTickTime_ = SDL_GetTicks();
    dropInterval_ = cfg.baseDropInterval;
    
    LOG_INFO("Game initialized successfully");
    LOG_INFO("Difficulty: %s", cfg.getDifficultyName());
    LOG_INFO("Controls: Arrows=Move, Space=Drop, P=Pause, R=Restart, D=Difficulty");
    
    return true;
}

void Game::cleanup() {
    LOG_INFO("Cleaning up game resources...");
    
    renderer_.cleanup();
    
    if (window_) {
        SDL_DestroyWindow(window_);
        window_ = nullptr;
    }
    
    SDL_Quit();
    LOG_INFO("Cleanup complete");
}

void Game::tick() {
    Uint32 currentTime = SDL_GetTicks();
    Uint32 deltaTime = currentTime - lastTickTime_;
    lastTickTime_ = currentTime;
    
    handleEvents();
    update(deltaTime);
    render();
}

void Game::run() {
    LOG_INFO("Starting game loop");
    
#ifdef __EMSCRIPTEN__
    // Emscripten 主循环通过 main.cpp 中的回调处理
#else
    while (running_) {
        tick();
        SDL_Delay(16); // ~60 FPS
    }
#endif
    
    LOG_INFO("Game loop ended");
}

void Game::handleEvents() {
    SDL_Event event;
    Uint32 currentTime = SDL_GetTicks();
    
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            LOG_INFO("Quit event received");
            running_ = false;
            return;
        }
        
        if (event.type == SDL_KEYDOWN) {
            SDL_Keycode key = event.key.keysym.sym;
            
            switch (key) {
                case SDLK_LEFT:
                    if (state_ == GameState::Playing) {
                        if (currentTime - lastMoveTime_ >= MOVE_DELAY) {
                            moveLeft();
                            lastMoveTime_ = currentTime;
                        }
                    }
                    break;
                    
                case SDLK_RIGHT:
                    if (state_ == GameState::Playing) {
                        if (currentTime - lastMoveTime_ >= MOVE_DELAY) {
                            moveRight();
                            lastMoveTime_ = currentTime;
                        }
                    }
                    break;
                    
                case SDLK_DOWN:
                    if (state_ == GameState::Playing) {
                        moveDown();
                    }
                    break;
                    
                case SDLK_UP:
                    if (state_ == GameState::Playing) {
                        if (currentTime - lastRotateTime_ >= ROTATE_DELAY) {
                            rotatePiece();
                            lastRotateTime_ = currentTime;
                        }
                    }
                    break;
                    
                case SDLK_SPACE:
                    if (state_ == GameState::Playing) {
                        hardDrop();
                    }
                    break;
                    
                case SDLK_p:
                    if (state_ == GameState::Playing) {
                        state_ = GameState::Paused;
                        LOG_INFO("Game paused");
                    } else if (state_ == GameState::Paused) {
                        state_ = GameState::Playing;
                        lastDropTime_ = SDL_GetTicks();
                        LOG_INFO("Game resumed");
                    }
                    break;
                    
                case SDLK_r:
                    restart();
                    break;
                    
                case SDLK_d:
                    if (state_ == GameState::Paused || state_ == GameState::GameOver) {
                        toggleDifficulty();
                    }
                    break;
                    
                case SDLK_ESCAPE:
                    LOG_INFO("Escape pressed, exiting");
                    running_ = false;
                    break;
                    
                default:
                    break;
            }
        }
    }
}

void Game::update(Uint32 deltaTime) {
    const auto& cfg = CONFIG;
    float dt = deltaTime / 1000.0f;
    
    // 更新粒子系统
    renderer_.updateParticles(dt);
    renderer_.updateScreenShake(dt);
    
    // 消行动画状态
    if (state_ == GameState::ClearingLines) {
        clearAnimTimer_ += deltaTime;
        if (clearAnimTimer_ >= (Uint32)cfg.clearAnimationInterval) {
            clearAnimTimer_ = 0;
            clearAnimFrame_++;
            if (clearAnimFrame_ >= cfg.clearAnimationFrames) {
                // 动画结束，执行消行
                board_.executeClear();
                updateScore(linesPendingClear_);
                
                // 添加粒子效果
                if (cfg.enableAnimations) {
                    for (int i = 0; i < linesPendingClear_; ++i) {
                        for (int j = 0; j < 10; ++j) {
                            renderer_.addParticles(
                                cfg.boardOffsetX + j * cfg.cellSize + cfg.cellSize / 2,
                                cfg.boardOffsetY + 300,
                                TETROMINO_COLORS[rand() % TETROMINO_TYPES],
                                3);
                        }
                    }
                }
                
                linesPendingClear_ = 0;
                clearAnimFrame_ = 0;
                state_ = GameState::Playing;
                spawnNewPiece();
            }
        }
        return;
    }
    
    // 非游戏中状态不更新
    if (state_ != GameState::Playing) {
        return;
    }
    
    // 自动下落
    Uint32 currentTime = SDL_GetTicks();
    if (currentTime - lastDropTime_ >= dropInterval_) {
        lastDropTime_ = currentTime;
        
        if (validateMove(0, 1)) {
            currentPiece_.move(0, 1);
        } else {
            lockPiece();
        }
    }
}

void Game::render() {
    const auto& cfg = CONFIG;
    
    renderer_.beginFrame();
    
    // 渲染背景
    renderer_.renderBackground();
    
    // 渲染标题
    renderer_.renderTitle();
    
    // 渲染游戏区域
    renderer_.renderBoardBackground();
    renderer_.renderGrid();
    
    // 渲染游戏板
    bool clearingLines = (state_ == GameState::ClearingLines);
    renderer_.renderBoard(board_, clearingLines, clearAnimFrame_);
    
    // 渲染当前方块
    if (state_ == GameState::Playing || state_ == GameState::ClearingLines) {
        renderer_.renderGhostPiece(currentPiece_, board_);
        renderer_.renderCurrentPiece(currentPiece_);
    }
    
    // 渲染预览
    renderer_.renderPreview(nextPiece_, secondNextPiece_);
    
    // 渲染 UI
    renderer_.renderUI(score_, level_, linesCleared_, cfg.getDifficultyName());
    
    // 渲染粒子
    if (cfg.enableAnimations) {
        renderer_.renderParticles();
    }
    
    // 渲染游戏状态覆盖
    if (state_ == GameState::Paused) {
        renderer_.renderGameState("PAUSED", "Press P to Resume, D to Change Difficulty");
    } else if (state_ == GameState::GameOver) {
        renderer_.renderGameState("GAME OVER", "Press R to Restart, D to Change Difficulty");
    }
    
    // 渲染控制提示
    renderer_.renderControls();
    
    renderer_.endFrame();
}

bool Game::validateMove(int dx, int dy) const {
    return board_.canPlace(currentPiece_, 
                           currentPiece_.getX() + dx, 
                           currentPiece_.getY() + dy, 
                           currentPiece_.getRotation());
}

bool Game::validateRotation() const {
    int newRotation = (currentPiece_.getRotation() + 1) % 4;
    return board_.canPlace(currentPiece_, 
                           currentPiece_.getX(), 
                           currentPiece_.getY(), 
                           newRotation);
}

void Game::spawnNewPiece() {
    currentPiece_ = nextPiece_;
    currentPiece_.reset();
    nextPiece_ = secondNextPiece_;
    secondNextPiece_.randomize();
    
    // 检查是否可以放置新方块
    if (!board_.canPlace(currentPiece_, currentPiece_.getX(), currentPiece_.getY(), currentPiece_.getRotation())) {
        state_ = GameState::GameOver;
        LOG_INFO("Game Over! Final Score: %d, Level: %d, Lines: %d", score_, level_, linesCleared_);
        
        // 游戏结束震动效果
        if (CONFIG.enableAnimations) {
            renderer_.setScreenShake(2.0f, 0.5f);
        }
    }
}

void Game::moveLeft() {
    if (validateMove(-1, 0)) {
        currentPiece_.move(-1, 0);
        LOG_DEBUG("Moved left");
    }
}

void Game::moveRight() {
    if (validateMove(1, 0)) {
        currentPiece_.move(1, 0);
        LOG_DEBUG("Moved right");
    }
}

void Game::moveDown() {
    if (validateMove(0, 1)) {
        currentPiece_.move(0, 1);
        lastDropTime_ = SDL_GetTicks();
        LOG_DEBUG("Moved down");
    }
}

void Game::hardDrop() {
    int dropDistance = 0;
    while (validateMove(0, 1)) {
        currentPiece_.move(0, 1);
        score_ += CONFIG.hardDropBonus;
        dropDistance++;
    }
    
    LOG_DEBUG("Hard drop: %d cells", dropDistance);
    
    // 硬降震动效果
    if (CONFIG.enableAnimations && dropDistance > 5) {
        renderer_.setScreenShake(0.5f, 0.1f);
    }
    
    lockPiece();
}

void Game::rotatePiece() {
    int newRotation = (currentPiece_.getRotation() + 1) % 4;
    
    // 尝试原地旋转
    if (board_.canPlace(currentPiece_, currentPiece_.getX(), currentPiece_.getY(), newRotation)) {
        currentPiece_.rotate();
        LOG_DEBUG("Rotated");
        return;
    }
    
    // Wall kick - 尝试左右偏移
    const int kicks[] = {-1, 1, -2, 2};
    for (int kick : kicks) {
        if (board_.canPlace(currentPiece_, currentPiece_.getX() + kick, currentPiece_.getY(), newRotation)) {
            currentPiece_.move(kick, 0);
            currentPiece_.rotate();
            LOG_DEBUG("Rotated with wall kick: %d", kick);
            return;
        }
    }
    
    LOG_DEBUG("Rotation blocked");
}

void Game::lockPiece() {
    board_.place(currentPiece_);
    LOG_DEBUG("Piece locked at (%d, %d)", currentPiece_.getX(), currentPiece_.getY());
    checkLines();
}

void Game::checkLines() {
    int lines = board_.clearLines();
    if (lines > 0) {
        linesPendingClear_ = lines;
        state_ = GameState::ClearingLines;
        clearAnimTimer_ = 0;
        clearAnimFrame_ = 0;
        
        LOG_INFO("Clearing %d lines", lines);
        
        // 消行震动
        if (CONFIG.enableAnimations) {
            renderer_.setScreenShake(0.3f * lines, 0.2f);
        }
    } else {
        spawnNewPiece();
    }
}

void Game::updateScore(int lines) {
    const auto& cfg = CONFIG;
    int baseScore = 0;
    
    switch (lines) {
        case 1: baseScore = cfg.scoreSingle; break;
        case 2: baseScore = cfg.scoreDouble; break;
        case 3: baseScore = cfg.scoreTriple; break;
        case 4: baseScore = cfg.scoreTetris; break;
    }
    
    int earnedScore = baseScore * level_;
    score_ += earnedScore;
    linesCleared_ += lines;
    
    LOG_INFO("Score +%d (total: %d), Lines: %d", earnedScore, score_, linesCleared_);
    
    updateLevel();
}

void Game::updateLevel() {
    const auto& cfg = CONFIG;
    int newLevel = (linesCleared_ / cfg.linesPerLevel) + 1;
    
    if (newLevel > level_) {
        level_ = newLevel;
        dropInterval_ = cfg.baseDropInterval - (level_ - 1) * cfg.speedDecreasePerLevel;
        if (dropInterval_ < (Uint32)cfg.minDropInterval) {
            dropInterval_ = cfg.minDropInterval;
        }
        
        LOG_INFO("Level Up! Level: %d, Drop Interval: %dms", level_, dropInterval_);
        
        // 升级特效
        if (cfg.enableAnimations) {
            renderer_.setScreenShake(1.0f, 0.3f);
            for (int i = 0; i < 20; ++i) {
                renderer_.addParticles(
                    rand() % cfg.windowWidth,
                    rand() % cfg.windowHeight,
                    {255, 215, 0, 255}, 5);
            }
        }
    }
}

void Game::restart() {
    LOG_INFO("Restarting game...");
    
    const auto& cfg = CONFIG;
    
    board_.clear();
    currentPiece_.randomize();
    nextPiece_.randomize();
    secondNextPiece_.randomize();
    score_ = 0;
    level_ = 1;
    linesCleared_ = 0;
    dropInterval_ = cfg.baseDropInterval;
    state_ = GameState::Playing;
    lastDropTime_ = SDL_GetTicks();
    
    LOG_INFO("Game restarted. Difficulty: %s", cfg.getDifficultyName());
}

void Game::toggleDifficulty() {
    ConfigManager::getInstance().nextDifficulty();
    dropInterval_ = CONFIG.baseDropInterval;
    
    LOG_INFO("Difficulty changed to: %s", CONFIG.getDifficultyName());
}
