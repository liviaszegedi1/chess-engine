#ifndef PAWN_H
#define PAWN_H

#include "piece.h"

class Pawn : public Piece {
public:
    Pawn(Colour colour, int x, int y);
    Piece* clone() const override;
    std::string getSymbol() const override;
    int getValue() const override;
    bool canMove(int newX, int newY, Piece* const board[8][8]) const override;
};

#endif // PAWN_H
