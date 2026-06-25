#include "bishop.h"

Bishop::Bishop(Colour colour, int x, int y) : Piece(colour, x, y) {}

Piece* Bishop::clone() const {
    return new Bishop(colour, x, y);
}

std::string Bishop::getSymbol() const {
    return (colour == white) ? "♝" : "♗";
}

int Bishop::getValue() const {
    return 3;
}

bool Bishop::canMove(int newX, int newY, Piece* const board[8][8]) const {
    if (!isInBounds(newX, newY)) return false;
    if (abs(newX - x) != abs(newY - y)) return false; ///if not diagonal return false
    return isPathClear(newX, newY, board) && isEnemyOrEmpty(newX, newY, board);
}
