#include "piece.h"

Piece::Piece(Colour colour, int x, int y) : colour(colour), x(x), y(y) {} //constructor
Piece::~Piece() {} //destructor

void Piece::setPosition(int newX, int newY) { //setting position
    x = newX;
    y = newY;
}

int Piece::getX() const {
    return x;
}

int Piece::getY() const {
    return y;
}

Colour Piece::getColor() const {
    return colour;
}

bool Piece::isKing() const {
    return false; //default is not king
}

bool Piece::isInBounds(int row, int col) {
    return row >= 0 && row < 8 && col >= 0 && col < 8; //8 by 8 2d array
}

bool Piece::isEnemyOrEmpty(int newX, int newY, const Piece* const board[8][8]) const {
    return !board[newX][newY] || board[newX][newY]->getColor() != colour;
}

bool Piece::isPathClear(int toX, int toY, Piece* const board[8][8]) const {
    const int dx = toX - x; //d is a measure of distence how far we move
    const int dy = toY - y;
    int stepX = (dx == 0) ? 0 : dx / abs(dx);
    int stepY = (dy == 0) ? 0 : dy / abs(dy);
    // If dx = 3 → stepX = 1 (right)
            // If dx = -2 → stepX = -1 (left)
            // If dx = 0 → stepX = 0 (no x movement)
    for (int i = x + stepX, j = y + stepY; i != toX || j != toY; i += stepX, j += stepY) { //continue until reaching goal
        if (board[i][j]) return false; //if the path is blocked return false
    } 
    return true;
}
