#ifndef BISHOP_H
#define BISHOP_H

#include "piece.h"

class Bishop : public Piece {
public:
    Bishop(Colour colour, int x, int y);

    Piece* clone() const override;
    std::string getSymbol() const override;
    int getValue() const override;
    bool canMove(int newX, int newY, Piece* const board[8][8]) const override;
};

#endif // BISHOP_H
