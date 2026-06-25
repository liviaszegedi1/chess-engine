#include <iostream>
#include <string>
#include <cctype>
#include <cstdlib>
#include <ctime>
#include "board.h"
#include "piece.h"
#include "types.h"
#include "king.h"
#include "queen.h"
#include "rook.h"
#include "bishop.h"
#include "knight.h"
#include "pawn.h"

using namespace std;

int main() {
    Board gameBoard; //create a new board
    gameBoard.setup(); //setup the base positions

    cout << "Initial Board:\n";
    gameBoard.print();

    while (true) { //run until game ends
        if (gameBoard.isCheckmate((Piece* (*)[8]) gameBoard.getBoard(), gameBoard.getCurrentPlayer())) { //check for checkmate
            cout << (gameBoard.getCurrentPlayer() == white ? "Black" : "White")
                 << " wins by checkmate!\n";
            break;
        }

        if (gameBoard.isKingInCheck(gameBoard.getBoard(), gameBoard.getCurrentPlayer())) { //check for check
            cout << (gameBoard.getCurrentPlayer() == white ? "White" : "Black")
                 << " is in check!\n";
        }

        cout << "Current evaluation (positive favors white): "
             << gameBoard.getBoardScore() << "\n"; //display the current score

        if (gameBoard.getCurrentPlayer() == white) { //whites turn
            string from, to; //get input
            cout << "\nWhite's turn. Enter your move (e.g., e2 e4) or 'exit': ";
            cin >> from; //get input
            if (from == "exit" || to == "exit") {
                cout << "Exiting and saving game...\n";
                break;
            }
            cin >> to;

            if (from.length() != 2 || to.length() != 2) { //ensure 2 character coordinates
                cout << "Invalid input format. Use format like e2 e4.\n"; 
                continue;
            }

            int fromX = from[1] - '1'; //convert from algebraic notation
            int fromY = tolower(from[0]) - 'a';
            int toX = to[1] - '1';
            int toY = tolower(to[0]) - 'a';

            if (gameBoard.movePiece(fromX, fromY, toX, toY)) { //attempt to move
                cout << "Move successful!\n";
                gameBoard.print();
                gameBoard.switchPlayer();
            } else {
                cout << "Invalid move! Try again.\n";
            }

        } else {
            cout << "\nBlack's turn (AI is thinking)...\n";  //black's turn

            int fromX, fromY, toX, toY;
            if (!gameBoard.chooseBestMove(black, 4, fromX, fromY, toX, toY)) { //calling logic functions
                cout << "AI cannot find a valid move. Game over.\n";
                break;
            }

            char fromCol = 'a' + fromY; //convert to algerbraic notation
            char toCol = 'a' + toY;
            cout << "AI moves: " << fromCol << fromX + 1
                 << " to " << toCol << toX + 1 << "\n";

            if (gameBoard.movePiece(fromX, fromY, toX, toY)) {
                gameBoard.print();
                gameBoard.switchPlayer(); //swich back to player
            } else {
                cerr << "AI move invalid! Terminating game. \n";
                break;
            }
        }
    }

    gameBoard.saveToFile("chessboard.txt"); //save the board to a file after game is over
    return 0;
}

//g++ -std=c++17 -o chess main.cpp board.cpp piece.cpp king.cpp queen.cpp rook.cpp bishop.cpp knight.cpp pawn.cpp
//./chess