#include "renderer.h"
#include "logger.h"
#include <cstring>
#include <cstdlib>
#include <cmath>

// 5x7 像素字体数据 (ASCII 32-127)
static const unsigned char PIXEL_FONT_DATA[][7] = {
    // 空格 (32)
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    // ! (33)
    {0x04, 0x04, 0x04, 0x04, 0x00, 0x04, 0x00},
    // " (34)
    {0x0A, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00},
    // # (35)
    {0x0A, 0x1F, 0x0A, 0x1F, 0x0A, 0x00, 0x00},
    // $ (36)
    {0x04, 0x0F, 0x14, 0x0E, 0x05, 0x1E, 0x04},
    // % (37)
    {0x19, 0x19, 0x02, 0x04, 0x08, 0x13, 0x13},
    // & (38)
    {0x08, 0x14, 0x08, 0x15, 0x12, 0x0D, 0x00},
    // ' (39)
    {0x04, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00},
    // ( (40)
    {0x02, 0x04, 0x08, 0x08, 0x08, 0x04, 0x02},
    // ) (41)
    {0x08, 0x04, 0x02, 0x02, 0x02, 0x04, 0x08},
    // * (42)
    {0x00, 0x04, 0x15, 0x0E, 0x15, 0x04, 0x00},
    // + (43)
    {0x00, 0x04, 0x04, 0x1F, 0x04, 0x04, 0x00},
    // , (44)
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x08},
    // - (45)
    {0x00, 0x00, 0x00, 0x1F, 0x00, 0x00, 0x00},
    // . (46)
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00},
    // / (47)
    {0x01, 0x02, 0x04, 0x08, 0x10, 0x00, 0x00},
    // 0-9 (48-57)
    {0x0E, 0x11, 0x13, 0x15, 0x19, 0x0E, 0x00}, // 0
    {0x04, 0x0C, 0x04, 0x04, 0x04, 0x0E, 0x00}, // 1
    {0x0E, 0x11, 0x01, 0x06, 0x08, 0x1F, 0x00}, // 2
    {0x0E, 0x11, 0x06, 0x01, 0x11, 0x0E, 0x00}, // 3
    {0x02, 0x06, 0x0A, 0x12, 0x1F, 0x02, 0x00}, // 4
    {0x1F, 0x10, 0x1E, 0x01, 0x11, 0x0E, 0x00}, // 5
    {0x06, 0x08, 0x1E, 0x11, 0x11, 0x0E, 0x00}, // 6
    {0x1F, 0x01, 0x02, 0x04, 0x08, 0x08, 0x00}, // 7
    {0x0E, 0x11, 0x0E, 0x11, 0x11, 0x0E, 0x00}, // 8
    {0x0E, 0x11, 0x11, 0x0F, 0x01, 0x0E, 0x00}, // 9
    // : (58)
    {0x00, 0x00, 0x04, 0x00, 0x04, 0x00, 0x00},
    // ; (59)
    {0x00, 0x00, 0x04, 0x00, 0x04, 0x08, 0x00},
    // < (60)
    {0x02, 0x04, 0x08, 0x10, 0x08, 0x04, 0x02},
    // = (61)
    {0x00, 0x00, 0x1F, 0x00, 0x1F, 0x00, 0x00},
    // > (62)
    {0x08, 0x04, 0x02, 0x01, 0x02, 0x04, 0x08},
    // ? (63)
    {0x0E, 0x11, 0x02, 0x04, 0x00, 0x04, 0x00},
    // @ (64)
    {0x0E, 0x11, 0x17, 0x17, 0x16, 0x10, 0x0E},
    // A-Z (65-90)
    {0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x00}, // A
    {0x1E, 0x11, 0x1E, 0x11, 0x11, 0x1E, 0x00}, // B
    {0x0E, 0x11, 0x10, 0x10, 0x11, 0x0E, 0x00}, // C
    {0x1E, 0x11, 0x11, 0x11, 0x11, 0x1E, 0x00}, // D
    {0x1F, 0x10, 0x1E, 0x10, 0x10, 0x1F, 0x00}, // E
    {0x1F, 0x10, 0x1E, 0x10, 0x10, 0x10, 0x00}, // F
    {0x0E, 0x11, 0x10, 0x17, 0x11, 0x0E, 0x00}, // G
    {0x11, 0x11, 0x1F, 0x11, 0x11, 0x11, 0x00}, // H
    {0x0E, 0x04, 0x04, 0x04, 0x04, 0x0E, 0x00}, // I
    {0x07, 0x02, 0x02, 0x02, 0x12, 0x0C, 0x00}, // J
    {0x11, 0x12, 0x14, 0x18, 0x14, 0x12, 0x11}, // K
    {0x10, 0x10, 0x10, 0x10, 0x10, 0x1F, 0x00}, // L
    {0x11, 0x1B, 0x15, 0x11, 0x11, 0x11, 0x00}, // M
    {0x11, 0x19, 0x15, 0x13, 0x11, 0x11, 0x00}, // N
    {0x0E, 0x11, 0x11, 0x11, 0x11, 0x0E, 0x00}, // O
    {0x1E, 0x11, 0x11, 0x1E, 0x10, 0x10, 0x00}, // P
    {0x0E, 0x11, 0x11, 0x15, 0x12, 0x0D, 0x00}, // Q
    {0x1E, 0x11, 0x11, 0x1E, 0x14, 0x12, 0x11}, // R
    {0x0E, 0x11, 0x10, 0x0E, 0x01, 0x1E, 0x00}, // S
    {0x1F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x00}, // T
    {0x11, 0x11, 0x11, 0x11, 0x11, 0x0E, 0x00}, // U
    {0x11, 0x11, 0x11, 0x11, 0x0A, 0x04, 0x00}, // V
    {0x11, 0x11, 0x11, 0x15, 0x15, 0x0A, 0x00}, // W
    {0x11, 0x0A, 0x04, 0x04, 0x0A, 0x11, 0x00}, // X
    {0x11, 0x0A, 0x04, 0x04, 0x04, 0x04, 0x00}, // Y
    {0x1F, 0x01, 0x02, 0x04, 0x08, 0x1F, 0x00}, // Z
};

Renderer::Renderer()
    : renderer_(nullptr)
    , particleCount_(0)
    , shakeIntensity_(0)
    , shakeDuration_(0)
    , shakeTimer_(0)
    , shakeOffsetX_(0)
    , shakeOffsetY_(0)
{
    memset(particles_, 0, sizeof(particles_));
}

Renderer::~Renderer() {
    cleanup();
}

bool Renderer::init(SDL_Window* window) {
    renderer_ = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer_) {
        LOG_ERROR("Failed to create renderer: %s", SDL_GetError());
        return false;
    }
    
    SDL_SetRenderDrawBlendMode(renderer_, SDL_BLENDMODE_BLEND);
    
#ifdef USE_SDL_TTF
    if (TTF_Init() < 0) {
        LOG_WARNING("SDL_ttf initialization failed: %s, using pixel font", TTF_GetError());
    } else {
        LOG_INFO("SDL_ttf initialized successfully");
    }
#endif
    
    LOG_INFO("Renderer initialized successfully");
    return true;
}

void Renderer::cleanup() {
#ifdef USE_SDL_TTF
    for (auto& pair : fonts_) {
        if (pair.second) {
            TTF_CloseFont(pair.second);
        }
    }
    fonts_.clear();
    TTF_Quit();
#endif
    
    if (renderer_) {
        SDL_DestroyRenderer(renderer_);
        renderer_ = nullptr;
    }
}

void Renderer::beginFrame() {
    // 应用屏幕震动偏移
    if (shakeDuration_ > 0) {
        SDL_RenderSetViewport(renderer_, nullptr);
    }
}

void Renderer::endFrame() {
    SDL_RenderPresent(renderer_);
}

void Renderer::renderBackground() {
    // 渐变背景
    drawGradientRect(0, 0, CONFIG.windowWidth, CONFIG.windowHeight,
                     COLOR_BACKGROUND, {15, 15, 30, 255});
    
    // 背景装饰 - 网格线
    SDL_SetRenderDrawColor(renderer_, 30, 30, 50, 50);
    for (int x = 0; x < CONFIG.windowWidth; x += 50) {
        SDL_RenderDrawLine(renderer_, x, 0, x, CONFIG.windowHeight);
    }
    for (int y = 0; y < CONFIG.windowHeight; y += 50) {
        SDL_RenderDrawLine(renderer_, 0, y, CONFIG.windowWidth, y);
    }
}

void Renderer::renderBoardBackground() {
    const auto& cfg = CONFIG;
    int boardW = cfg.boardWidth * cfg.cellSize;
    int boardH = cfg.boardHeight * cfg.cellSize;
    
    // 外发光效果
    for (int i = 3; i > 0; --i) {
        SDL_SetRenderDrawColor(renderer_, COLOR_BORDER.r, COLOR_BORDER.g, COLOR_BORDER.b, 30 * i);
        SDL_Rect glowRect = {
            cfg.boardOffsetX - 3 - i * 2 + shakeOffsetX_,
            cfg.boardOffsetY - 3 - i * 2 + shakeOffsetY_,
            boardW + 6 + i * 4,
            boardH + 6 + i * 4
        };
        SDL_RenderDrawRect(renderer_, &glowRect);
    }
    
    // 边框
    drawRectWithBorder(
        cfg.boardOffsetX - 3 + shakeOffsetX_,
        cfg.boardOffsetY - 3 + shakeOffsetY_,
        boardW + 6, boardH + 6,
        COLOR_BOARD_BG, COLOR_BORDER, 3);
}

void Renderer::renderGrid() {
    const auto& cfg = CONFIG;
    
    SDL_SetRenderDrawColor(renderer_, COLOR_GRID.r, COLOR_GRID.g, COLOR_GRID.b, 100);
    
    // 垂直线
    for (int i = 1; i < cfg.boardWidth; ++i) {
        SDL_RenderDrawLine(renderer_,
            cfg.boardOffsetX + i * cfg.cellSize + shakeOffsetX_,
            cfg.boardOffsetY + shakeOffsetY_,
            cfg.boardOffsetX + i * cfg.cellSize + shakeOffsetX_,
            cfg.boardOffsetY + cfg.boardHeight * cfg.cellSize + shakeOffsetY_);
    }
    
    // 水平线
    for (int i = 1; i < cfg.boardHeight; ++i) {
        SDL_RenderDrawLine(renderer_,
            cfg.boardOffsetX + shakeOffsetX_,
            cfg.boardOffsetY + i * cfg.cellSize + shakeOffsetY_,
            cfg.boardOffsetX + cfg.boardWidth * cfg.cellSize + shakeOffsetX_,
            cfg.boardOffsetY + i * cfg.cellSize + shakeOffsetY_);
    }
}

void Renderer::renderBoard(const Board& board, bool clearingLines, int animFrame) {
    const auto& cfg = CONFIG;
    
    for (int row = 0; row < cfg.boardHeight; ++row) {
        // 消行动画
        if (clearingLines && board.isLineComplete(row)) {
            if (animFrame % 2 == 0) {
                // 闪烁白色
                for (int col = 0; col < cfg.boardWidth; ++col) {
                    int x = cfg.boardOffsetX + col * cfg.cellSize + shakeOffsetX_;
                    int y = cfg.boardOffsetY + row * cfg.cellSize + shakeOffsetY_;
                    
                    // 计算闪烁强度
                    float intensity = 1.0f - (animFrame / (float)cfg.clearAnimationFrames) * 0.5f;
                    Color white = {
                        (unsigned char)(255 * intensity),
                        (unsigned char)(255 * intensity),
                        (unsigned char)(255 * intensity),
                        255
                    };
                    drawCell(x, y, cfg.cellSize, white);
                }
            }
            continue;
        }
        
        for (int col = 0; col < cfg.boardWidth; ++col) {
            int cell = board.getCell(row, col);
            if (cell > 0) {
                int x = cfg.boardOffsetX + col * cfg.cellSize + shakeOffsetX_;
                int y = cfg.boardOffsetY + row * cfg.cellSize + shakeOffsetY_;
                Color color = TETROMINO_COLORS[cell - 1];
                drawCell(x, y, cfg.cellSize, color);
            }
        }
    }
}

void Renderer::renderTetromino(const Tetromino& piece, int offsetX, int offsetY, int cellSize, bool isGhost) {
    Color color = piece.getColor();
    if (isGhost) {
        color.a = 80;
    }
    
    for (int row = 0; row < 4; ++row) {
        for (int col = 0; col < 4; ++col) {
            if (piece.getCell(row, col)) {
                int x = offsetX + col * cellSize;
                int y = offsetY + row * cellSize;
                drawCell(x, y, cellSize, color, isGhost);
            }
        }
    }
}

void Renderer::renderCurrentPiece(const Tetromino& piece) {
    const auto& cfg = CONFIG;
    int offsetX = cfg.boardOffsetX + piece.getX() * cfg.cellSize + shakeOffsetX_;
    int offsetY = cfg.boardOffsetY + piece.getY() * cfg.cellSize + shakeOffsetY_;
    
    Color color = piece.getColor();
    
    for (int row = 0; row < 4; ++row) {
        for (int col = 0; col < 4; ++col) {
            if (piece.getCell(row, col)) {
                int x = offsetX + col * cfg.cellSize;
                int y = offsetY + row * cfg.cellSize;
                
                if (y >= cfg.boardOffsetY + shakeOffsetY_) {
                    drawCell(x, y, cfg.cellSize, color);
                }
            }
        }
    }
}

void Renderer::renderGhostPiece(const Tetromino& piece, const Board& board) {
    if (!CONFIG.showGhostPiece) return;
    
    const auto& cfg = CONFIG;
    
    // 计算幽灵方块位置
    int ghostY = piece.getY();
    while (board.canPlace(piece, piece.getX(), ghostY + 1, piece.getRotation())) {
        ghostY++;
    }
    
    if (ghostY == piece.getY()) return;
    
    int offsetX = cfg.boardOffsetX + piece.getX() * cfg.cellSize + shakeOffsetX_;
    int offsetY = cfg.boardOffsetY + ghostY * cfg.cellSize + shakeOffsetY_;
    
    Color color = piece.getColor();
    color.a = 60;
    
    for (int row = 0; row < 4; ++row) {
        for (int col = 0; col < 4; ++col) {
            if (piece.getCell(row, col)) {
                int x = offsetX + col * cfg.cellSize;
                int y = offsetY + row * cfg.cellSize;
                
                if (y >= cfg.boardOffsetY + shakeOffsetY_) {
                    drawCell(x, y, cfg.cellSize, color, true);
                }
            }
        }
    }
}

void Renderer::renderPreview(const Tetromino& nextPiece, const Tetromino& secondNextPiece) {
    const auto& cfg = CONFIG;
    
    // 标题
    renderTextShadow("NEXT", cfg.sidebarX + cfg.previewWidth / 2, cfg.previewY - 25,
                     COLOR_TEXT, true, 16);
    
    // 预览区背景
    drawRectWithBorder(cfg.sidebarX - 2, cfg.previewY - 2,
                       cfg.previewWidth + 4, cfg.previewHeight + 4,
                       COLOR_BOARD_BG, COLOR_BORDER, 2);
    
    // 计算单个预览方块区域的高度
    int singlePreviewHeight = (cfg.previewHeight - cfg.previewSpacing) / 2;
    
    // 渲染第一个预览方块（下一个）
    int offsetX1 = cfg.sidebarX + (cfg.previewWidth - 4 * cfg.previewCellSize) / 2;
    int offsetY1 = cfg.previewY + (singlePreviewHeight - 4 * cfg.previewCellSize) / 2;
    renderTetromino(nextPiece, offsetX1, offsetY1, cfg.previewCellSize);
    
    // 渲染分隔线
    int separatorY = cfg.previewY + singlePreviewHeight + cfg.previewSpacing / 2;
    SDL_SetRenderDrawColor(renderer_, COLOR_BORDER.r, COLOR_BORDER.g, COLOR_BORDER.b, 80);
    SDL_RenderDrawLine(renderer_, 
                       cfg.sidebarX + 10, separatorY,
                       cfg.sidebarX + cfg.previewWidth - 10, separatorY);
    
    // 渲染第二个预览方块（再下一个）
    int offsetX2 = cfg.sidebarX + (cfg.previewWidth - 4 * cfg.previewCellSize) / 2;
    int offsetY2 = cfg.previewY + singlePreviewHeight + cfg.previewSpacing + 
                   (singlePreviewHeight - 4 * cfg.previewCellSize) / 2;
    renderTetromino(secondNextPiece, offsetX2, offsetY2, cfg.previewCellSize);
}

void Renderer::renderUI(int score, int level, int lines, const char* difficultyName) {
    const auto& cfg = CONFIG;
    
    // 分数
    renderTextShadow("SCORE", cfg.sidebarX + cfg.previewWidth / 2, cfg.scoreY,
                     COLOR_TEXT_DIM, true, 14);
    char scoreStr[16];
    snprintf(scoreStr, sizeof(scoreStr), "%06d", score);
    renderTextShadow(scoreStr, cfg.sidebarX + cfg.previewWidth / 2, cfg.scoreY + 25,
                     COLOR_TEXT, true, 20);
    
    // 等级
    renderTextShadow("LEVEL", cfg.sidebarX + cfg.previewWidth / 2, cfg.levelY,
                     COLOR_TEXT_DIM, true, 14);
    char levelStr[8];
    snprintf(levelStr, sizeof(levelStr), "%02d", level);
    renderTextShadow(levelStr, cfg.sidebarX + cfg.previewWidth / 2, cfg.levelY + 25,
                     COLOR_TEXT, true, 20);
    
    // 消行数
    renderTextShadow("LINES", cfg.sidebarX + cfg.previewWidth / 2, cfg.linesY,
                     COLOR_TEXT_DIM, true, 14);
    char linesStr[8];
    snprintf(linesStr, sizeof(linesStr), "%03d", lines);
    renderTextShadow(linesStr, cfg.sidebarX + cfg.previewWidth / 2, cfg.linesY + 25,
                     COLOR_TEXT, true, 20);
    
    // 难度显示
    renderTextShadow("DIFF", cfg.sidebarX + cfg.previewWidth / 2, cfg.linesY + 70,
                     COLOR_TEXT_DIM, true, 12);
    renderTextShadow(difficultyName, cfg.sidebarX + cfg.previewWidth / 2, cfg.linesY + 90,
                     {0, 245, 255, 255}, true, 14);
}

void Renderer::renderGameState(const char* state, const char* hint) {
    const auto& cfg = CONFIG;
    int centerX = cfg.boardOffsetX + cfg.boardWidth * cfg.cellSize / 2;
    int centerY = cfg.boardOffsetY + cfg.boardHeight * cfg.cellSize / 2;
    
    // 半透明遮罩
    SDL_SetRenderDrawColor(renderer_, 0, 0, 0, 180);
    SDL_Rect overlay = {
        cfg.boardOffsetX, cfg.boardOffsetY,
        cfg.boardWidth * cfg.cellSize, cfg.boardHeight * cfg.cellSize
    };
    SDL_RenderFillRect(renderer_, &overlay);
    
    // 状态文字
    renderTextShadow(state, centerX, centerY - 10, COLOR_BORDER, true, 24);
    
    // 提示文字
    if (hint && strlen(hint) > 0) {
        renderTextShadow(hint, centerX, centerY + 25, COLOR_TEXT_DIM, true, 12);
    }
}

void Renderer::renderTitle() {
    renderTextShadow("TETRIS", CONFIG.windowWidth / 2, 35, COLOR_BORDER, true, 28);
}

void Renderer::renderControls() {
    // 控制提示已移至 HTML 页面显示
}

void Renderer::renderText(const std::string& text, int x, int y, Color color,
                          bool centered, int fontSize) {
#ifdef USE_SDL_TTF
    TTF_Font* font = getFont(fontSize);
    if (font) {
        SDL_Color sdlColor = {color.r, color.g, color.b, color.a};
        SDL_Surface* surface = TTF_RenderText_Blended(font, text.c_str(), sdlColor);
        if (surface) {
            SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer_, surface);
            if (texture) {
                int w = surface->w;
                int h = surface->h;
                int drawX = centered ? x - w / 2 : x;
                int drawY = y - h / 2;
                SDL_Rect destRect = {drawX, drawY, w, h};
                SDL_RenderCopy(renderer_, texture, nullptr, &destRect);
                SDL_DestroyTexture(texture);
            }
            SDL_FreeSurface(surface);
        }
        return;
    }
#endif
    
    // 回退到像素字体
    int scale = fontSize / 8;
    if (scale < 1) scale = 1;
    renderPixelText(text, x, y, color, scale, centered);
}

void Renderer::renderTextShadow(const std::string& text, int x, int y, Color color,
                                 bool centered, int fontSize) {
    // 阴影
    Color shadow = {0, 0, 0, 150};
    renderText(text, x + 2, y + 2, shadow, centered, fontSize);
    // 主文字
    renderText(text, x, y, color, centered, fontSize);
}

void Renderer::drawRect(int x, int y, int w, int h, Color color, bool filled) {
    SDL_SetRenderDrawColor(renderer_, color.r, color.g, color.b, color.a);
    SDL_Rect rect = {x, y, w, h};
    if (filled) {
        SDL_RenderFillRect(renderer_, &rect);
    } else {
        SDL_RenderDrawRect(renderer_, &rect);
    }
}

void Renderer::drawRectWithBorder(int x, int y, int w, int h,
                                   Color fillColor, Color borderColor, int borderWidth) {
    // 填充
    drawRect(x, y, w, h, fillColor, true);
    
    // 边框
    SDL_SetRenderDrawColor(renderer_, borderColor.r, borderColor.g, borderColor.b, borderColor.a);
    for (int i = 0; i < borderWidth; ++i) {
        SDL_Rect rect = {x + i, y + i, w - i * 2, h - i * 2};
        SDL_RenderDrawRect(renderer_, &rect);
    }
}

void Renderer::drawCell(int x, int y, int size, Color color, bool isGhost) {
    // 外部颜色
    SDL_SetRenderDrawColor(renderer_, color.r, color.g, color.b, color.a);
    SDL_Rect outer = {x + 1, y + 1, size - 2, size - 2};
    SDL_RenderFillRect(renderer_, &outer);
    
    if (!isGhost) {
        // 高光效果 (左上)
        SDL_SetRenderDrawColor(renderer_,
            std::min(255, color.r + 60),
            std::min(255, color.g + 60),
            std::min(255, color.b + 60),
            color.a);
        SDL_Rect highlightTop = {x + 2, y + 2, size - 6, 3};
        SDL_RenderFillRect(renderer_, &highlightTop);
        SDL_Rect highlightLeft = {x + 2, y + 2, 3, size - 6};
        SDL_RenderFillRect(renderer_, &highlightLeft);
        
        // 阴影效果 (右下)
        SDL_SetRenderDrawColor(renderer_,
            std::max(0, color.r - 60),
            std::max(0, color.g - 60),
            std::max(0, color.b - 60),
            color.a);
        SDL_Rect shadowRight = {x + size - 5, y + 5, 3, size - 7};
        SDL_RenderFillRect(renderer_, &shadowRight);
        SDL_Rect shadowBottom = {x + 5, y + size - 5, size - 7, 3};
        SDL_RenderFillRect(renderer_, &shadowBottom);
        
        // 内部高光点
        SDL_SetRenderDrawColor(renderer_, 255, 255, 255, 80);
        SDL_Rect innerHighlight = {x + 4, y + 4, 4, 4};
        SDL_RenderFillRect(renderer_, &innerHighlight);
    } else {
        // 幽灵方块边框
        SDL_SetRenderDrawColor(renderer_, color.r, color.g, color.b, 150);
        SDL_Rect border = {x + 1, y + 1, size - 2, size - 2};
        SDL_RenderDrawRect(renderer_, &border);
    }
}

void Renderer::drawGradientRect(int x, int y, int w, int h, Color topColor, Color bottomColor) {
    for (int i = 0; i < h; ++i) {
        float t = (float)i / h;
        unsigned char r = (unsigned char)(topColor.r + (bottomColor.r - topColor.r) * t);
        unsigned char g = (unsigned char)(topColor.g + (bottomColor.g - topColor.g) * t);
        unsigned char b = (unsigned char)(topColor.b + (bottomColor.b - topColor.b) * t);
        SDL_SetRenderDrawColor(renderer_, r, g, b, 255);
        SDL_RenderDrawLine(renderer_, x, y + i, x + w, y + i);
    }
}

void Renderer::addParticles(int x, int y, Color color, int count) {
    for (int i = 0; i < count && particleCount_ < MAX_PARTICLES; ++i) {
        Particle& p = particles_[particleCount_++];
        p.x = (float)x;
        p.y = (float)y;
        p.vx = (rand() % 200 - 100) / 10.0f;
        p.vy = (rand() % 200 - 150) / 10.0f;
        p.life = 0.5f + (rand() % 50) / 100.0f;
        p.maxLife = p.life;
        p.color = color;
        p.size = 2.0f + (rand() % 30) / 10.0f;
    }
}

void Renderer::updateParticles(float deltaTime) {
    int writeIndex = 0;
    for (int i = 0; i < particleCount_; ++i) {
        particles_[i].update(deltaTime);
        if (particles_[i].isAlive()) {
            if (writeIndex != i) {
                particles_[writeIndex] = particles_[i];
            }
            ++writeIndex;
        }
    }
    particleCount_ = writeIndex;
}

void Renderer::renderParticles() {
    for (int i = 0; i < particleCount_; ++i) {
        const Particle& p = particles_[i];
        float alpha = (p.life / p.maxLife) * p.color.a;
        SDL_SetRenderDrawColor(renderer_, p.color.r, p.color.g, p.color.b, (Uint8)alpha);
        SDL_Rect rect = {(int)p.x, (int)p.y, (int)p.size, (int)p.size};
        SDL_RenderFillRect(renderer_, &rect);
    }
}

void Renderer::setScreenShake(float intensity, float duration) {
    shakeIntensity_ = intensity;
    shakeDuration_ = duration;
    shakeTimer_ = duration;
}

void Renderer::updateScreenShake(float deltaTime) {
    if (shakeTimer_ > 0) {
        shakeTimer_ -= deltaTime;
        float factor = shakeTimer_ / shakeDuration_;
        shakeOffsetX_ = (int)((rand() % 10 - 5) * shakeIntensity_ * factor);
        shakeOffsetY_ = (int)((rand() % 10 - 5) * shakeIntensity_ * factor);
    } else {
        shakeOffsetX_ = 0;
        shakeOffsetY_ = 0;
    }
}

#ifdef USE_SDL_TTF
bool Renderer::loadFont(const std::string& path, int size) {
    if (fonts_.find(size) != fonts_.end()) {
        return true;
    }
    
    TTF_Font* font = TTF_OpenFont(path.c_str(), size);
    if (!font) {
        LOG_WARNING("Failed to load font %s: %s", path.c_str(), TTF_GetError());
        return false;
    }
    
    fonts_[size] = font;
    LOG_INFO("Loaded font %s at size %d", path.c_str(), size);
    return true;
}

TTF_Font* Renderer::getFont(int size) {
    auto it = fonts_.find(size);
    if (it != fonts_.end()) {
        return it->second;
    }
    return nullptr;
}
#else
bool Renderer::loadFont(const std::string& path, int size) {
    (void)path;
    (void)size;
    return false;
}
#endif

void Renderer::renderPixelChar(char c, int x, int y, Color color, int scale) {
    if (c < 32 || c > 90) {
        // 不支持的字符
        if (c >= 'a' && c <= 'z') {
            c = c - 'a' + 'A'; // 转大写
        } else {
            return;
        }
    }
    
    int index = c - 32;
    if (index < 0 || index >= (int)(sizeof(PIXEL_FONT_DATA) / sizeof(PIXEL_FONT_DATA[0]))) {
        return;
    }
    
    SDL_SetRenderDrawColor(renderer_, color.r, color.g, color.b, color.a);
    
    for (int row = 0; row < 7; ++row) {
        unsigned char rowData = PIXEL_FONT_DATA[index][row];
        for (int col = 0; col < 5; ++col) {
            if (rowData & (0x10 >> col)) {
                SDL_Rect pixel = {
                    x + col * scale,
                    y + row * scale,
                    scale, scale
                };
                SDL_RenderFillRect(renderer_, &pixel);
            }
        }
    }
}

void Renderer::renderPixelText(const std::string& text, int x, int y, Color color,
                                int scale, bool centered) {
    int charWidth = 6 * scale;
    int charHeight = 7 * scale;
    int totalWidth = (int)text.length() * charWidth;
    
    int startX = centered ? x - totalWidth / 2 : x;
    int startY = y - charHeight / 2;
    
    for (size_t i = 0; i < text.length(); ++i) {
        renderPixelChar(text[i], startX + (int)i * charWidth, startY, color, scale);
    }
}

int Renderer::getTextWidth(const std::string& text, int fontSize) {
#ifdef USE_SDL_TTF
    TTF_Font* font = getFont(fontSize);
    if (font) {
        int w, h;
        TTF_SizeText(font, text.c_str(), &w, &h);
        return w;
    }
#endif
    return (int)text.length() * (fontSize / 8) * 6;
}
