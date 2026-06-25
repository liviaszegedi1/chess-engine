#ifndef KING_H
#define KING_H
#include "piece.h"

class King : public Piece {
public:
    King(Colour color, int x, int y);

    std::string getSymbol() const override;
    Piece* clone() const override;
    int getValue() const override;
    bool isKing() const override;
    bool canMove(int newX, int newY, Piece* const board[8][8]) const override;
};
#endif 