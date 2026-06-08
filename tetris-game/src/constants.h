#ifndef CONSTANTS_H
#define CONSTANTS_H

// 游戏区域尺寸
constexpr int BOARD_WIDTH = 10;
constexpr int BOARD_HEIGHT = 20;
constexpr int CELL_SIZE = 30;

// 窗口尺寸
constexpr int WINDOW_WIDTH = 500;
constexpr int WINDOW_HEIGHT = 800;

// 游戏区域位置
constexpr int BOARD_OFFSET_X = 30;
constexpr int BOARD_OFFSET_Y = 80;

// 侧边栏位置
constexpr int SIDEBAR_X = 350;
constexpr int PREVIEW_Y = 100;
constexpr int PREVIEW_GAP = 15;
constexpr int SCORE_Y = 380;
constexpr int LEVEL_Y = 480;
constexpr int LINES_Y = 580;

// 预览区尺寸
constexpr int PREVIEW_SIZE = 120;
constexpr int PREVIEW_CELL = 22;

// 方块类型数量
constexpr int TETROMINO_TYPES = 7;

// 游戏速度 (毫秒)
constexpr int BASE_DROP_INTERVAL = 1000;
constexpr int MIN_DROP_INTERVAL = 100;
constexpr int SPEED_DECREASE_PER_LEVEL = 80;

// 计分规则
constexpr int SCORE_SINGLE = 100;
constexpr int SCORE_DOUBLE = 300;
constexpr int SCORE_TRIPLE = 500;
constexpr int SCORE_TETRIS = 800;

// 升级所需消行数
constexpr int LINES_PER_LEVEL = 10;

// 颜色定义 (RGBA)
struct Color {
  unsigned char r, g, b, a;
};

// 背景与UI颜色
constexpr Color COLOR_BACKGROUND = {26, 26, 46, 255};
constexpr Color COLOR_BOARD_BG = {22, 33, 62, 255};
constexpr Color COLOR_GRID = {15, 52, 96, 255};
constexpr Color COLOR_BORDER = {233, 69, 96, 255};
constexpr Color COLOR_TEXT = {255, 255, 255, 255};
constexpr Color COLOR_TEXT_DIM = {160, 160, 160, 255};

// 方块颜色
constexpr Color TETROMINO_COLORS[TETROMINO_TYPES] = {
    {0, 245, 255, 255},  // I - 青色
    {255, 215, 0, 255},  // O - 金色
    {155, 89, 182, 255}, // T - 紫色
    {46, 204, 113, 255}, // S - 绿色
    {231, 76, 60, 255},  // Z - 红色
    {52, 152, 219, 255}, // J - 蓝色
    {243, 156, 18, 255}  // L - 橙色
};

// 方块形状定义 (4x4矩阵, 4种旋转状态)
// I 方块
constexpr int SHAPE_I[4][4][4] = {
    {{0, 0, 0, 0}, {1, 1, 1, 1}, {0, 0, 0, 0}, {0, 0, 0, 0}},
    {{0, 0, 1, 0}, {0, 0, 1, 0}, {0, 0, 1, 0}, {0, 0, 1, 0}},
    {{0, 0, 0, 0}, {0, 0, 0, 0}, {1, 1, 1, 1}, {0, 0, 0, 0}},
    {{0, 1, 0, 0}, {0, 1, 0, 0}, {0, 1, 0, 0}, {0, 1, 0, 0}}};

// O 方块
constexpr int SHAPE_O[4][4][4] = {
    {{0, 1, 1, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
    {{0, 1, 1, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
    {{0, 1, 1, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
    {{0, 1, 1, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}};

// T 方块
constexpr int SHAPE_T[4][4][4] = {
    {{0, 1, 0, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
    {{0, 1, 0, 0}, {0, 1, 1, 0}, {0, 1, 0, 0}, {0, 0, 0, 0}},
    {{0, 0, 0, 0}, {1, 1, 1, 0}, {0, 1, 0, 0}, {0, 0, 0, 0}},
    {{0, 1, 0, 0}, {1, 1, 0, 0}, {0, 1, 0, 0}, {0, 0, 0, 0}}};

// S 方块
constexpr int SHAPE_S[4][4][4] = {
    {{0, 1, 1, 0}, {1, 1, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
    {{0, 1, 0, 0}, {0, 1, 1, 0}, {0, 0, 1, 0}, {0, 0, 0, 0}},
    {{0, 0, 0, 0}, {0, 1, 1, 0}, {1, 1, 0, 0}, {0, 0, 0, 0}},
    {{1, 0, 0, 0}, {1, 1, 0, 0}, {0, 1, 0, 0}, {0, 0, 0, 0}}};

// Z 方块
constexpr int SHAPE_Z[4][4][4] = {
    {{1, 1, 0, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
    {{0, 0, 1, 0}, {0, 1, 1, 0}, {0, 1, 0, 0}, {0, 0, 0, 0}},
    {{0, 0, 0, 0}, {1, 1, 0, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}},
    {{0, 1, 0, 0}, {1, 1, 0, 0}, {1, 0, 0, 0}, {0, 0, 0, 0}}};

// J 方块
constexpr int SHAPE_J[4][4][4] = {
    {{1, 0, 0, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
    {{0, 1, 1, 0}, {0, 1, 0, 0}, {0, 1, 0, 0}, {0, 0, 0, 0}},
    {{0, 0, 0, 0}, {1, 1, 1, 0}, {0, 0, 1, 0}, {0, 0, 0, 0}},
    {{0, 1, 0, 0}, {0, 1, 0, 0}, {1, 1, 0, 0}, {0, 0, 0, 0}}};

// L 方块
constexpr int SHAPE_L[4][4][4] = {
    {{0, 0, 1, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
    {{0, 1, 0, 0}, {0, 1, 0, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}},
    {{0, 0, 0, 0}, {1, 1, 1, 0}, {1, 0, 0, 0}, {0, 0, 0, 0}},
    {{1, 1, 0, 0}, {0, 1, 0, 0}, {0, 1, 0, 0}, {0, 0, 0, 0}}};

#endif // CONSTANTS_H
