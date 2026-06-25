// Rook.h
#ifndef ROOK_H
#define ROOK_H

#include "piece.h"

class Rook : public Piece {
public:
    Rook(Colour colour, int x, int y);
    Piece* clone() const override;
    std::string getSymbol() const override;
    int getValue() const override;
    bool canMove(int newX, int newY, Piece* const board[8][8]) const override;
};

#endif // ROOK_H
