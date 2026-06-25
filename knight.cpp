#include "knight.h"

Knight::Knight(Colour colour, int x, int y) : Piece(colour, x, y) {}
Piece* Knight::clone() const {
    return new Knight(colour, x, y);
}
std::string Knight::getSymbol() const {
    return (colour == white) ? "♞" : "♘";
}
int Knight::getValue() const {
    return 3;
}
bool Knight::canMove(int newX, int newY, Piece* const board[8][8]) const {
    if (!isInBounds(newX, newY)) return false;

    int dx = abs(newX - x);
    int dy = abs(newY - y);

    return ((dx == 2 && dy == 1) || (dx == 1 && dy == 2)) && //move 2 up/down and 1 left/right or 1 up/down and 2 left/right
           isEnemyOrEmpty(newX, newY, board);
}
