#include "rook.h"

Rook::Rook(Colour colour, int x, int y) : Piece(colour, x, y) {}

Piece* Rook::clone() const {
    return new Rook(colour, x, y);
}
std::string Rook::getSymbol() const {
    return (colour == white) ? "♜" : "♖";
}
int Rook::getValue() const {
    return 5;
}
bool Rook::canMove(int newX, int newY, Piece* const board[8][8]) const {
    if (!isInBounds(newX, newY)) return false;
    if (x != newX && y != newY) return false; //no diagonal
    return isPathClear(newX, newY, board) && isEnemyOrEmpty(newX, newY, board);
}
