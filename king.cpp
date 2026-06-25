#include "king.h"

King::King(Colour color, int x, int y) : Piece(color, x, y) {}

std::string King::getSymbol() const { //getter for the symbol to print out the board later
    return (colour == white) ? "♚" : "♔";
}
Piece* King::clone() const {  //copy of the piece for deep copy
    return new King(colour, x, y);
}
bool King::isKing() const {
    return true;
}
int King::getValue() const { //set the king value to 1000 -> losing it ends the game
    return 1000;
}
bool King::canMove(int newX, int newY, Piece* const board[8][8]) const { //this is to check if king can move to new square
    if (!isInBounds(newX, newY)) return false; //check if in bounds inherited from piece method
    int dx = abs(newX - x);  //absolute because all distances are positive
    int dy = abs(newY - y);
    return dx <= 1 && dy <= 1 && isEnemyOrEmpty(newX, newY, board); //king moves 1 square in any direction
} 