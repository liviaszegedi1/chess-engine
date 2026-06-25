#ifndef KNIGHT_H
#define KNIGHT_H

#include "piece.h"

class Knight : public Piece {
public:
    Knight(Colour colour, int x, int y);
    Piece* clone() const override;
    std::string getSymbol() const override;
    int getValue() const override;
    bool canMove(int newX, int newY, Piece* const board[8][8]) const override;
};

#endif // KNIGHT_H
