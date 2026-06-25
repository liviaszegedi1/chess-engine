
#ifndef PIECE_H
#define PIECE_H

#include <cmath>
#include <string>
#include "types.h"

class Piece {
protected:
    Colour colour;
    int x, y; 

public:
    Piece(Colour colour, int x, int y);
    virtual ~Piece(); //virtual destructor for derived classes

    Colour getColor() const; //getter function for the colour
    int getX() const; //getter function for later
    int getY() const;
    void setPosition(int newX, int newY);

    virtual int getValue() const = 0; //returns relative value
    virtual Piece* clone() const = 0; //creates copy 1 piece
    virtual std::string getSymbol() const = 0; //symbol getter
    virtual bool canMove(int newX, int newY, Piece* const board[8][8]) const = 0;  //check if its a valid move
    virtual bool isKing() const; //check if king for later functions like isincheck

    bool isEnemyOrEmpty(int newX, int newY, const Piece* const board[8][8]) const;  //helper function to see if it is empty or if it is an enemy colour returns true if yes
    static bool isInBounds(int row, int col); //check if move is in bounds
    bool isPathClear(int toX, int toY, Piece* const board[8][8]) const; //check if there are pieces between target and current position
};

#endif // PIECE_H