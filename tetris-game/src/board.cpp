#include "board.h"
#include <cstring>

Board::Board() {
    clear();
}

void Board::clear() {
    memset(grid_, 0, sizeof(grid_));
    memset(linesToClear_, false, sizeof(linesToClear_));
}

bool Board::canPlace(const Tetromino& tetromino, int x, int y, int rotation) const {
    Tetromino temp = tetromino;
    temp.setPosition(x, y);
    temp.setRotation(rotation);
    
    for (int row = 0; row < 4; ++row) {
        for (int col = 0; col < 4; ++col) {
            if (temp.getCell(row, col)) {
                int boardX = x + col;
                int boardY = y + row;
                
                // 检查边界
                if (boardX < 0 || boardX >= BOARD_WIDTH || boardY >= BOARD_HEIGHT) {
                    return false;
                }
                
                // 允许在顶部以上
                if (boardY < 0) {
                    continue;
                }
                
                // 检查碰撞
                if (grid_[boardY][boardX] != 0) {
                    return false;
                }
            }
        }
    }
    return true;
}

void Board::place(const Tetromino& tetromino) {
    int typeValue = static_cast<int>(tetromino.getType()) + 1;
    
    for (int row = 0; row < 4; ++row) {
        for (int col = 0; col < 4; ++col) {
            if (tetromino.getCell(row, col)) {
                int boardX = tetromino.getX() + col;
                int boardY = tetromino.getY() + row;
                
                if (boardY >= 0 && boardY < BOARD_HEIGHT && 
                    boardX >= 0 && boardX < BOARD_WIDTH) {
                    grid_[boardY][boardX] = typeValue;
                }
            }
        }
    }
}

int Board::clearLines() {
    int linesCleared = 0;
    
    // 标记需要消除的行
    for (int row = 0; row < BOARD_HEIGHT; ++row) {
        if (isLineComplete(row)) {
            linesToClear_[row] = true;
            ++linesCleared;
        }
    }
    
    return linesCleared;
}

bool Board::isLineComplete(int row) const {
    if (row < 0 || row >= BOARD_HEIGHT) return false;
    
    for (int col = 0; col < BOARD_WIDTH; ++col) {
        if (grid_[row][col] == 0) {
            return false;
        }
    }
    return true;
}

void Board::markLineForClear(int row) {
    if (row >= 0 && row < BOARD_HEIGHT) {
        linesToClear_[row] = true;
    }
}

bool Board::hasLinesToClear() const {
    for (int row = 0; row < BOARD_HEIGHT; ++row) {
        if (linesToClear_[row]) {
            return true;
        }
    }
    return false;
}

void Board::executeClear() {
    // 从下往上处理，消除标记的行
    int writeRow = BOARD_HEIGHT - 1;
    
    for (int readRow = BOARD_HEIGHT - 1; readRow >= 0; --readRow) {
        if (!linesToClear_[readRow]) {
            if (writeRow != readRow) {
                memcpy(grid_[writeRow], grid_[readRow], sizeof(grid_[readRow]));
            }
            --writeRow;
        }
    }
    
    // 清空顶部空出的行
    while (writeRow >= 0) {
        memset(grid_[writeRow], 0, sizeof(grid_[writeRow]));
        --writeRow;
    }
    
    // 重置标记
    memset(linesToClear_, false, sizeof(linesToClear_));
}

int Board::getCell(int row, int col) const {
    if (row < 0 || row >= BOARD_HEIGHT || col < 0 || col >= BOARD_WIDTH) {
        return 0;
    }
    return grid_[row][col];
}

bool Board::isGameOver() const {
    // 检查顶部两行是否有方块
    for (int col = 0; col < BOARD_WIDTH; ++col) {
        if (grid_[0][col] != 0 || grid_[1][col] != 0) {
            return true;
        }
    }
    return false;
}
