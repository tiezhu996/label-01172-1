#ifndef BOARD_H
#define BOARD_H

#include "constants.h"
#include "tetromino.h"

class Board {
public:
    Board();
    
    // 重置游戏板
    void clear();
    
    // 检查方块是否可以放置在指定位置
    bool canPlace(const Tetromino& tetromino, int x, int y, int rotation) const;
    
    // 将方块固定到游戏板上
    void place(const Tetromino& tetromino);
    
    // 消除完成的行，返回消除的行数
    int clearLines();
    
    // 获取指定单元格的值 (0=空, 1-7=方块类型+1)
    int getCell(int row, int col) const;
    
    // 检查游戏是否结束
    bool isGameOver() const;
    
    // 用于消行动画
    bool isLineComplete(int row) const;
    void markLineForClear(int row);
    bool hasLinesToClear() const;
    void executeClear();

private:
    int grid_[BOARD_HEIGHT][BOARD_WIDTH];
    bool linesToClear_[BOARD_HEIGHT];
};

#endif // BOARD_H
