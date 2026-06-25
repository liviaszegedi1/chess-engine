#include "queen.h"

Queen::Queen(Colour colour, int x, int y) : Piece(colour, x, y) {}
Piece* Queen::clone() const {
    return new Queen(colour, x, y);
}
std::string Queen::getSymbol() const {
    return (colour == white) ? "♛" : "♕";
}
int Queen::getValue() const {
    return 9;
}
bool Queen::canMove(int newX, int newY, Piece* const board[8][8]) const {
    if (!isInBounds(newX, newY)) return false;
    int dx = abs(newX - x);  //measure how far queen moves
    int dy = abs(newY - y);
    if ((dx == 0 && dy == 0) || (dx != 0 && dy != 0 && dx != dy)) return false; //check if no move or move that is not straight or diagonal
    
    return isPathClear(newX, newY, board) && isEnemyOrEmpty(newX, newY, board); 
}
