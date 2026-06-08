#include "tetromino.h"
#include <cstdlib>
#include <ctime>

Tetromino::Tetromino() : type_(TetrominoType::I), x_(3), y_(0), rotation_(0) {
    static bool seeded = false;
    if (!seeded) {
        srand(static_cast<unsigned>(time(nullptr)));
        seeded = true;
    }
}

Tetromino::Tetromino(TetrominoType type) : type_(type), x_(3), y_(0), rotation_(0) {}

void Tetromino::setType(TetrominoType type) {
    type_ = type;
    rotation_ = 0;
}

void Tetromino::setPosition(int x, int y) {
    x_ = x;
    y_ = y;
}

void Tetromino::move(int dx, int dy) {
    x_ += dx;
    y_ += dy;
}

void Tetromino::rotate(bool clockwise) {
    if (clockwise) {
        rotation_ = (rotation_ + 1) % 4;
    } else {
        rotation_ = (rotation_ + 3) % 4;
    }
}

void Tetromino::setRotation(int rotation) {
    rotation_ = rotation % 4;
}

const int (*Tetromino::getShape() const)[4][4] {
    switch (type_) {
        case TetrominoType::I: return SHAPE_I;
        case TetrominoType::O: return SHAPE_O;
        case TetrominoType::T: return SHAPE_T;
        case TetrominoType::S: return SHAPE_S;
        case TetrominoType::Z: return SHAPE_Z;
        case TetrominoType::J: return SHAPE_J;
        case TetrominoType::L: return SHAPE_L;
        default: return SHAPE_I;
    }
}

int Tetromino::getCell(int row, int col) const {
    if (row < 0 || row >= 4 || col < 0 || col >= 4) {
        return 0;
    }
    const int (*shape)[4][4] = getShape();
    return shape[rotation_][row][col];
}

Color Tetromino::getColor() const {
    return TETROMINO_COLORS[static_cast<int>(type_)];
}

void Tetromino::reset() {
    x_ = 3;
    y_ = 0;
    rotation_ = 0;
}

void Tetromino::randomize() {
    type_ = static_cast<TetrominoType>(rand() % TETROMINO_TYPES);
    reset();
}
