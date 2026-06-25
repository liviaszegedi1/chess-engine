#include "board.h"
#include "piece.h"
#include "king.h"
#include "queen.h"
#include "rook.h"
#include "bishop.h"
#include "knight.h"
#include "pawn.h"
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <algorithm>

using namespace std;

Board::Board() : currentPlayer(white) { //constructor
    clearBoard();
}

Board::~Board() { //destructor
    deleteAllPieces();
}
//copy constructor
Board::Board(const Board& other) : currentPlayer(other.currentPlayer) { //constant reference to another board object
    clearBoard();
    for (int i = 0; i < 8; ++i)
        for (int j = 0; j < 8; ++j)
            board[i][j] = other.board[i][j] ? other.board[i][j]->clone() : nullptr; //if the other board has a piece then create a copy of that piece at that coordinate
}

Board& Board::operator=(const Board& other) { //operator overloading; self-asseignment check, board1=board2
    if (this != &other) {
        deleteAllPieces();
        clearBoard();
        for (int i = 0; i < 8; ++i) //same logic as copy constructor
            for (int j = 0; j < 8; ++j)
                board[i][j] = other.board[i][j] ? other.board[i][j]->clone() : nullptr;
    }
    return *this; //returns a referance to the current object allowing board1=board2
}

void Board::clearBoard() { //set all squares to nullptr
    for (int i = 0; i < 8; ++i)
        for (int j = 0; j < 8; ++j)
            board[i][j] = nullptr;
}

void Board::deleteAllPieces() { //deletes all pieces andclears the board
    for (int i = 0; i < 8; ++i)
        for (int j = 0; j < 8; ++j)
            delete board[i][j];
    clearBoard();
}

Piece* const (&Board::getBoard() const)[8][8] { //returns read only reference to board
    return board;
}

Colour Board::getCurrentPlayer() const { //getter for current player
    return currentPlayer;
}

void Board::switchPlayer() { //toggles turns between AI and player
    currentPlayer = (currentPlayer == white) ? black : white;
}
//This function moves a piece if all rules are validated
bool Board::movePiece(int fromX, int fromY, int toX, int toY) {
    if (!Piece::isInBounds(fromX, fromY) || !Piece::isInBounds(toX, toY)) return false; //check if both coordinated are valid
    Piece* piece = board[fromX][fromY];
    if (!piece || !piece->canMove(toX, toY, board)) return false; //a piece exist at that location and can legally move to destination
    Piece* captured = board[toX][toY]; //store potential capture 
    board[toX][toY] = piece; //move pointer
    board[fromX][fromY] = nullptr; //clear old position
    piece->setPosition(toX, toY); //update new position
    if (isKingInCheck(board, piece->getColor())) { //if king is in check, reverse this process
        board[fromX][fromY] = piece;
        board[toX][toY] = captured;
        piece->setPosition(fromX, fromY);
        return false;
    }
    //pawn promotion
    if (Pawn* pawn = dynamic_cast<Pawn*>(piece)) { //check if pawn
        if ((pawn->getColor() == white && toX == 7) || (pawn->getColor() == black && toX == 0)) { //check if reached promotion rank
            delete board[toX][toY]; //clear existing piece
            board[toX][toY] = new Queen(pawn->getColor(), toX, toY); //create new queen at that square
        } else {
            if (captured && captured != piece) delete captured; //if captured delete
        }
    } else {
        if (captured && captured != piece) delete captured; //delete capured piece
    }
    return true;
}

//this function cdetermines wheather a ertain colour is in check
bool Board::isKingInCheck(Piece* const board[8][8], Colour colour) const {
    int kingX = -1, kingY = -1; //start with invalid coordinates
    bool found = false;
    for (int i = 0; i < 8 && !found; ++i) { //terminate early if king is not found
        for (int j = 0; j < 8 && !found; ++j) {
            if (board[i][j] && board[i][j]->getColor() == colour && board[i][j]->isKing()) { //square not empty, matches plalyer colour, is a king
                kingX = i; kingY = j; found = true; //assign coordinates
            }
        }
    }
    if (!found) return false;
    for (int i = 0; i < 8; ++i) { //check for opponent pieces
        for (int j = 0; j < 8; ++j) {
            Piece* p = board[i][j];
            if (p && p->getColor() != colour) { //ignore empty and own pieces
                int oldX = p->getX(), oldY = p->getY(); //save original position to return later
                p->setPosition(i, j);
                if (p->canMove(kingX, kingY, board)) { //check if a piece can legally move to an opponent square
                    p->setPosition(oldX, oldY); //restore original position
                    return true;
                }
                p->setPosition(oldX, oldY); //ensure old position
            }
        }
    }
    return false;
}
//This function determines if the specified color's king is in checkmate 
bool Board::isCheckmate(Piece* (*board)[8], Colour colour) const {
    if (!isKingInCheck(board, colour)) return false; //confirm king in check
    for (int fromX = 0; fromX < 8; ++fromX) {
        for (int fromY = 0; fromY < 8; ++fromY) {
            Piece* piece = board[fromX][fromY];
            if (!piece || piece->getColor() != colour) continue; //skip empthy and opponet pieces
            for (int toX = 0; toX < 8; ++toX) {
                for (int toY = 0; toY < 8; ++toY) {
                    if (!Piece::isInBounds(toX, toY) || !piece->canMove(toX, toY, board)) continue; //skip out of board and illegal moves
                    Piece* captured = board[toX][toY]; //same logic ass isKingInCheck
                    board[toX][toY] = piece;
                    board[fromX][fromY] = nullptr;
                    piece->setPosition(toX, toY);
                    bool inCheck = isKingInCheck(board, colour); //check if it is still in check
                    board[fromX][fromY] = piece;
                    board[toX][toY] = captured;
                    piece->setPosition(fromX, fromY);
                    if (!inCheck) return false; //if any move not in check return
                }
            }
        }
    }
    return true; //if no escape move isCheckmate true
}

void Board::setup() {
    //white pieces
    board[0][0] = new Rook(white, 0, 0);
    board[0][1] = new Knight(white, 0, 1);
    board[0][2] = new Bishop(white, 0, 2);
    board[0][3] = new Queen(white, 0, 3);
    board[0][4] = new King(white, 0, 4);
    board[0][5] = new Bishop(white, 0, 5);
    board[0][6] = new Knight(white, 0, 6);
    board[0][7] = new Rook(white, 0, 7);
    for (int i = 0; i < 8; ++i) board[1][i] = new Pawn(white, 1, i);

    //black pieces
    board[7][0] = new Rook(black, 7, 0);
    board[7][1] = new Knight(black, 7, 1);
    board[7][2] = new Bishop(black, 7, 2);
    board[7][3] = new Queen(black, 7, 3);
    board[7][4] = new King(black, 7, 4);
    board[7][5] = new Bishop(black, 7, 5);
    board[7][6] = new Knight(black, 7, 6);
    board[7][7] = new Rook(black, 7, 7);
    for (int i = 0; i < 8; ++i) board[6][i] = new Pawn(black, 6, i);
}
//printing the board
void Board::print() const {
    cout << "  a b c d e f g h\n";
    for (int row = 7; row >= 0; --row) {
        cout << row + 1 << " ";
        for (int col = 0; col < 8; ++col) {
            Piece* p = board[row][col];
            cout << (p ? p->getSymbol() : ".") << " ";
        }
        cout << row + 1 << endl;
    }
    cout << "  a b c d e f g h\n";
}
//saving current board state to a file
void Board::saveToFile(const string& filename) const {
    ofstream out(filename);
    if (!out) {
        cerr << "Error opening file for writing.\n";
        return;
    }
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            Piece* piece = board[i][j];
            out << (piece ? piece->getSymbol() : ".") << " ";
        }
        out << "\n";
    }
}
//this functions calculates a material score base only on the standard piece values
int Board::getBoardScore() const {
    int score = 0;
    for (int x = 0; x < 8; ++x) {
        for (int y = 0; y < 8; ++y) {
            Piece* p = board[x][y];
            if (p) score += (p->getColor() == white ? p->getValue() : -p->getValue());
        }
    }
    return score;
}

//this function purpose is to calculate a numerical score representing how favorable the current board position is for a given color
int Board::evaluate(Colour perspective) const {
    int score = 0;
    for (int x = 0; x < 8; ++x) { //loop through all squares and skip empty ones
        for (int y = 0; y < 8; ++y) {
            Piece* piece = board[x][y];
            if (!piece) continue;

            int value = piece->getValue(); //get value just the pieces
            Colour pc = piece->getColor();

            score += (pc == white ? value : -value); 

            int threat = 0, protection = 0;

            for (int i = 0; i < 8; ++i) { //again loop through all squares and skip empty squares + attacker
                for (int j = 0; j < 8; ++j) {
                    Piece* attacker = board[i][j];
                    if (!attacker || attacker == piece) continue;

                    if (attacker->getColor() != pc && attacker->canMove(x, y, board)) {
                        threat++; //increment threat count if enemy can legally capture piece
                    } else if (attacker->getColor() == pc && attacker->canMove(x, y, board)) {
                        protection++; //if frendly piece and can legally move to the piece then increment protection
                    }
                    //if the piece can move to an enemy piece then add 1/2 of enemy score to own
                    if (piece->canMove(i, j, board) && board[i][j] && board[i][j]->getColor() != pc) {
                        score += (pc == white ? board[i][j]->getValue() / 3 : -board[i][j]->getValue() / 3);
                    }
                }
            }

            if ((x == 3 || x == 4) && (y == 3 || y == 4)) { //if the piece is in a central position than +/- 1
                score += (pc == white ? 1 : -1);
            }

            if (threat && !protection) //if the piece is under attack and has no defenders half the value of piece
                score += (pc == white ? value / 2 : -value / 2);
            else if (threat && protection) //if the piece is under attack but has defenfers 1/3 of value
                score += (pc == white ? value / 3 : -value / 3);
            else if (protection) //if he piece has defenders then add 1/3 of value (for black)
                score += (pc == white ? value / 3 : -value / 3);
        }
    }

    if (isKingInCheck(board, white)) score -= 15; //penalty for check
    if (isKingInCheck(board, black)) score += 15;

    return (perspective == white) ? score : -score;
}

//this function implements the minimax algorithm with alpha-beta pruning to find the best move
 int Board::minimax(int depth, bool maximizingPlayer, int alpha, int beta, Colour maxColour, Colour minColour) {
    if (depth == 0) return evaluate(maxColour); //always for ai

    if (isCheckmate(board, maximizingPlayer ? maxColour : minColour)) { //if ai is checkmated returns very small number (less moves = bad)
        return maximizingPlayer ? -1000 + depth : 1000 - depth;
    }

    int bestValue = maximizingPlayer ? -10000 : 10000;

    for (int fromX = 0; fromX < 8; ++fromX) {  //pieces
        for (int fromY = 0; fromY < 8; ++fromY) {
            Piece* piece = board[fromX][fromY];
            if (!piece || piece->getColor() != (maximizingPlayer ? maxColour : minColour)) continue; //only peces of current player

            for (int toX = 0; toX < 8; ++toX) { //moves
                for (int toY = 0; toY < 8; ++toY) {
                    if (!piece->canMove(toX, toY, board)) continue; //check all moves to current target 

                    Board newBoard(*this); //creating copy of board for safety 
                    if (!newBoard.movePiece(fromX, fromY, toX, toY)) continue; //skip illegal moves
                    int value = newBoard.evaluate(maxColour);  //always evaluate position
                    if (depth > 1) {
                        value = newBoard.minimax(depth - 1, !maximizingPlayer, alpha, beta, maxColour, minColour); //switches each turn, + depth for ai
                        value += maximizingPlayer ? depth : -depth; 
                    }
                    if (maximizingPlayer) { //if ai turn
                        bestValue = max(bestValue, value); //track highest score so far
                        alpha = max(alpha, bestValue); //update the ai's minimum
                    } else {
                        bestValue = min(bestValue, value); //track lowest score so far
                        beta = min(beta, bestValue); //update maximum
                    }
                    if (beta <= alpha) break; //stop searching destination for this piece better option elsewhere
                }
                if (beta <= alpha) break; //stop searching other pieces
            }
        }
    }
    return bestValue;
}

//this function uses minimax to select and store the best possible move for ai
bool Board::chooseBestMove(Colour aiColour, int depth, int& fromX, int& fromY, int& toX, int& toY) {
int bestScore = -10000; //start with worst possible score for ai
int moveCount = 0;  //counter for equally good moves
int bestMoves[100][4]; //store [fromX, fromY, toX, toY] for top move
Colour opponentColour = (aiColour == white) ? black : white; //determine enemy colour

for (int i = 0; i < 8; ++i) { //pieces
    for (int j = 0; j < 8; ++j) {
        Piece* piece = board[i][j];
        if (!piece || piece->getColor() != aiColour) continue; //skip empty or enemy 

        for (int x = 0; x < 8; ++x) { //destinations
            for (int y = 0; y < 8; ++y) {
                if (!piece->canMove(x, y, board)) continue; //skip enemy moves
                Board newBoard(*this); //copy of the board for safety
                if (!newBoard.movePiece(i, j, x, y)) continue; //check for illegal moves
                int score = newBoard.minimax(depth - 1, false, -10000, 10000, aiColour, opponentColour); //calling minimax, false: ext turn is is player

                score += rand() % 3 - 1; //adds either -1, 0 or 1 to randomize equally good moves

                if (score > bestScore) {
                    bestScore = score; //store as best move so far, next overwrites move
                    bestMoves[0][0] = i; //fromx
                    bestMoves[0][1] = j; //fromy
                    bestMoves[0][2] = x; //tox
                    bestMoves[0][3] = y; //toy
                    moveCount = 1; //reset counter, only 1 best move now
                } else if (score == bestScore && moveCount < 100) { //equally scoring move, store it too
                    bestMoves[moveCount][0] = i;
                    bestMoves[moveCount][1] = j;
                    bestMoves[moveCount][2] = x;
                    bestMoves[moveCount][3] = y;
                    moveCount++; //2 best moves now
                }
            }
        }
    }
}
if (moveCount > 0) {
    int randomIndex = rand() % moveCount; //choose one of the best scoring moves
    fromX = bestMoves[randomIndex][0]; //store coordinates
    fromY = bestMoves[randomIndex][1];
    toX = bestMoves[randomIndex][2];
    toY = bestMoves[randomIndex][3];
    return true;
}
fromX = fromY = toX = toY = -1; //invalid coordinates
return false;
}
