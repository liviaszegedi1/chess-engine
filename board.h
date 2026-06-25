// board.h
#ifndef BOARD_H
#define BOARD_H
#include "types.h"
#include "piece.h"
#include <string>
#include <string>

class Board {
private:
    Colour currentPlayer;

    void clearBoard();
    void deleteAllPieces();

public:
    Piece* board[8][8];
    Board();
    ~Board();
    Board(const Board& other);
    Board& operator=(const Board& other);

    void setup();
    void print() const;
    void saveToFile(const std::string& filename) const;

    Colour getCurrentPlayer() const;
    void switchPlayer();
    Piece* const (&getBoard() const)[8][8];

    bool movePiece(int fromX, int fromY, int toX, int toY);
    bool isKingInCheck(Piece* const board[8][8], Colour colour) const;
    bool isCheckmate(Piece* (*board)[8], Colour colour) const;

    int getBoardScore() const;
    int evaluate(Colour colour) const;
    int minimax(int depth, bool maximizingPlayer, int alpha, int beta, Colour maxColour, Colour minColour);
    bool chooseBestMove(Colour aiColour, int depth, int& fromX, int& fromY, int& toX, int& toY);

};
#endif 