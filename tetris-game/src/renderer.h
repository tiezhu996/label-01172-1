#ifndef RENDERER_H
#define RENDERER_H

#include "constants.h"
#include "config.h"
#include "board.h"
#include "tetromino.h"
#include <SDL2/SDL.h>
#include <string>
#include <unordered_map>

#ifdef USE_SDL_TTF
#include <SDL2/SDL_ttf.h>
#endif

// 动画效果类型
enum class AnimationType {
    None,
    LineClear,
    LevelUp,
    GameOver,
    HardDrop
};

// 粒子效果
struct Particle {
    float x, y;
    float vx, vy;
    float life;
    float maxLife;
    Color color;
    float size;
    
    bool isAlive() const { return life > 0; }
    
    void update(float dt) {
        x += vx * dt;
        y += vy * dt;
        vy += 500.0f * dt; // 重力
        life -= dt;
    }
};

// 渲染器类 - 负责所有渲染逻辑
class Renderer {
public:
    Renderer();
    ~Renderer();
    
    // 初始化与清理
    bool init(SDL_Window* window);
    void cleanup();
    
    // 主渲染流程
    void beginFrame();
    void endFrame();
    
    // 背景渲染
    void renderBackground();
    void renderBoardBackground();
    void renderGrid();
    
    // 游戏元素渲染
    void renderBoard(const Board& board, bool clearingLines = false, int animFrame = 0);
    void renderTetromino(const Tetromino& piece, int offsetX, int offsetY, int cellSize, bool isGhost = false);
    void renderCurrentPiece(const Tetromino& piece);
    void renderGhostPiece(const Tetromino& piece, const Board& board);
    void renderPreview(const Tetromino& nextPiece, const Tetromino& secondNextPiece);
    
    // UI 渲染
    void renderUI(int score, int level, int lines, const char* difficultyName);
    void renderGameState(const char* state, const char* hint);
    void renderTitle();
    void renderControls();
    
    // 文字渲染
    void renderText(const std::string& text, int x, int y, Color color, 
                    bool centered = false, int fontSize = 16);
    void renderTextShadow(const std::string& text, int x, int y, Color color,
                          bool centered = false, int fontSize = 16);
    
    // 图形基元
    void drawRect(int x, int y, int w, int h, Color color, bool filled = true);
    void drawRectWithBorder(int x, int y, int w, int h, Color fillColor, Color borderColor, int borderWidth = 2);
    void drawCell(int x, int y, int size, Color color, bool isGhost = false);
    void drawGradientRect(int x, int y, int w, int h, Color topColor, Color bottomColor);
    
    // 动画效果
    void addParticles(int x, int y, Color color, int count = 10);
    void updateParticles(float deltaTime);
    void renderParticles();
    
    // 特效
    void setScreenShake(float intensity, float duration);
    void updateScreenShake(float deltaTime);
    
    // 字体管理
    bool loadFont(const std::string& path, int size);

private:
    SDL_Renderer* renderer_;
    
#ifdef USE_SDL_TTF
    std::unordered_map<int, TTF_Font*> fonts_;
    TTF_Font* getFont(int size);
#endif
    
    // 粒子系统
    static constexpr int MAX_PARTICLES = 200;
    Particle particles_[MAX_PARTICLES];
    int particleCount_;
    
    // 屏幕震动
    float shakeIntensity_;
    float shakeDuration_;
    float shakeTimer_;
    int shakeOffsetX_;
    int shakeOffsetY_;
    
    // 内置像素字体数据 (用于无 SDL_ttf 的情况)
    void renderPixelChar(char c, int x, int y, Color color, int scale = 1);
    void renderPixelText(const std::string& text, int x, int y, Color color, int scale = 1, bool centered = false);
    
    // 辅助方法
    int getTextWidth(const std::string& text, int fontSize);
};

#endif // RENDERER_H
