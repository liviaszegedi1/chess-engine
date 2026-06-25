#include "pawn.h"

Pawn::Pawn(Colour colour, int x, int y) : Piece(colour, x, y) {}

Piece* Pawn::clone() const {
    return new Pawn(colour, x, y);
}
std::string Pawn::getSymbol() const {
    return (colour == white) ? "♟" : "♙";
}
int Pawn::getValue() const {
    return 1;
}
bool Pawn::canMove(int newX, int newY, Piece* const board[8][8]) const {
    if (!isInBounds(newX, newY)) return false;
    int direction = (colour == white) ? 1 : -1;

    if (newY == y && newX == x + direction) { //moving 1 foward
        return board[newX][newY] == nullptr;
    }

    if (newY == y && newX == x + 2 * direction) { //double start
        bool atStart = (colour == white && x == 1) || (colour == black && x == 6);
        return atStart &&
               board[x + direction][y] == nullptr &&
               board[newX][newY] == nullptr;
    }
    if (abs(newY - y) == 1 && newX == x + direction) { //diagonal capture
        return board[newX][newY] && isEnemyOrEmpty(newX, newY, board);
    }
    return false;
}
