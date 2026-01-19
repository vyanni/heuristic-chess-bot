#ifndef BOARD_H
#define BOARD_H

#include <string>
#include <cstdint>
#include "Move.h"
using namespace std;

class chessBoard{
    public:
    int getRank(int nthDigit);
    char getFile(int nthDigit);

    void fenToBoard(string fenPosition);
    string boardToFen();
    
    void printBoard();
    void moveToBoard(Move currentMove);

    uint64_t bitboardRank(int rank);
    uint64_t bitboardFile(char file);

    chessBoard();
    chessBoard(string fenPosition);

    uint64_t bitboardArray[14];
    uint8_t boardNum[64];

    bool getisWhitetoPlay();
    bool getEnPassant();

    private:
    /*
    uint64_t whiteBishop; 0
    uint64_t blackBishop; 1

    uint64_t whiteRook; 2
    uint64_t blackRook; 3

    uint64_t whiteQueen; 4
    uint64_t blackQueen; 5

    uint64_t whitePawn; 6
    uint64_t blackPawn; 7

    uint64_t whiteKing; 8
    uint64_t blackKing; 9

    uint64_t whiteKnight; 10
    uint64_t blackKnight; 11

    uint64_t allWhitePieces; 12
    uint64_t allBlackPieces; 13
    Order of the array
    */

    bool canCastleKingWhite;
    bool canCastleQueenWhite;

    bool canCastleKingBlack;
    bool canCastleQueenBlack;

    bool isWhitetoPlay;
    bool enPassant;
    bool isCheck; 
};

#endif