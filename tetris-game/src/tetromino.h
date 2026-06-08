#ifndef TETROMINO_H
#define TETROMINO_H

#include "constants.h"

enum class TetrominoType {
    I = 0, O, T, S, Z, J, L
};

class Tetromino {
public:
    Tetromino();
    explicit Tetromino(TetrominoType type);
    
    void setType(TetrominoType type);
    TetrominoType getType() const { return type_; }
    
    int getX() const { return x_; }
    int getY() const { return y_; }
    int getRotation() const { return rotation_; }
    
    void setPosition(int x, int y);
    void move(int dx, int dy);
    void rotate(bool clockwise = true);
    void setRotation(int rotation);
    
    // 获取当前形状的指定单元格
    int getCell(int row, int col) const;
    
    // 获取颜色
    Color getColor() const;
    
    // 重置到初始位置
    void reset();
    
    // 随机生成新方块
    void randomize();

private:
    TetrominoType type_;
    int x_, y_;
    int rotation_;
    
    const int (*getShape() const)[4][4];
};

#endif // TETROMINO_H
