using namespace std;
#include <iostream>
#include <sstream>
#include <vector>
#include "Board.h"
#include <cmath>

int chessBoard::getRank(int pos){
    return (pos / 8);
}

char chessBoard::getFile(int pos){
    char file = (pos % 8) + 'a';
    return file;
};

uint64_t chessBoard::bitboardRank(int rank){
    uint64_t rankBitboard = 0x00000000000000ff;
    rankBitboard << (8*(rank-1));
    return rankBitboard;
};

uint64_t chessBoard::bitboardFile(char file){
    uint64_t fileBitboard = 0x0101010101010101;
    fileBitboard << (file - 101);
    return fileBitboard;
};

chessBoard::chessBoard(){
    bitboardArray[3] = 0x81;
    bitboardArray[11] = 0x42;
    bitboardArray[1] = 0x24;
    bitboardArray[5] = 0x1;
    bitboardArray[9] = 0x8;
    bitboardArray[7] = 0xFF00;

    bitboardArray[2] = 0x8100000000000000;
    bitboardArray[10] = 0x4200000000000000;
    bitboardArray[0] = 0x2400000000000000;
    bitboardArray[4] = 0x1000000000000000;
    bitboardArray[8] = 0x800000000000000;
    bitboardArray[6] = 0xFF000000000000;

    bitboardArray[12] = bitboardArray[0] | bitboardArray[2] | bitboardArray[4] | bitboardArray[6] | bitboardArray[8] | bitboardArray[10];
    bitboardArray[13] = bitboardArray[1] | bitboardArray[3] | bitboardArray[5] | bitboardArray[7] | bitboardArray[9] | bitboardArray[11];
};

chessBoard::chessBoard(string fenPosition){
    fenToBoard(fenPosition);
};

bool chessBoard::getisWhitetoPlay(){
    return isWhitetoPlay;
};

void chessBoard::fenToBoard(string fenPosition){
    fill(begin(bitboardArray), end(bitboardArray), 0);

    stringstream fen(fenPosition);

    string boardPos;
    fen >> boardPos;

    int file = 0;
    int rank = 7;
    
    for(char piece : boardPos){
        switch(piece){
            case 'r': bitboardArray[3] += pow(2, (8*rank + file)); file++; break;
            case 'b': bitboardArray[1] += pow(2, (8*rank + file)); file++; break;
            case 'q': bitboardArray[5] += pow(2, (8*rank + file)); file++; break;
            case 'p': bitboardArray[7] += pow(2, (8*rank + file)); file++; break;
            case 'k': bitboardArray[9] += pow(2, (8*rank + file)); file++; break;
            case 'n': bitboardArray[11] += pow(2, (8*rank + file)); file++; break;

            case 'R': bitboardArray[2] += pow(2, (8*rank + file)); file++; break;
            case 'B': bitboardArray[0] += pow(2, (8*rank + file)); file++; break;
            case 'Q': bitboardArray[4] += pow(2, (8*rank + file)); file++; break;
            case 'P': bitboardArray[6] += pow(2, (8*rank + file)); file++; break;
            case 'K': bitboardArray[8] += pow(2, (8*rank + file)); file++; break;
            case 'N': bitboardArray[10] += pow(2, (8*rank + file)); file++; break;

            case '/': rank--; file = 0; break;

            default: 
                if(isdigit(piece)){    
                    file += (piece - '0');
                }
                break;
        }
    }

    char turn;
    fen >> turn;

    if(turn == 'w'){isWhitetoPlay = true;}
    else {isWhitetoPlay = false;}

    string castle;
    fen >> castle;

    /*for(char c : castle){
        switch(c){
            case 'Q':
            case 'K':
                whiteCastle.isKingMove = false;
                whiteCastle.isCheck = false;
                break;
            case 'q':
            case 'k':
                blackCastle.isKingMove = false;
                blackCastle.isCheck = false;
                break;
            default:
                blackCastle.isKingMove = true;
                whiteCastle.isKingMove = true;
        }
    }*/
};

void chessBoard::moveToBoard(Move currentMove){
    bitboardArray[currentMove.pieceIndex] ^= (1 << currentMove.startingSquareIndex) | (1 << currentMove.endingSquareIndex);

    if(currentMove.isCapture == true){
        bitboardArray[currentMove.capturedPieceIndex] ^= (1 << currentMove.endingSquareIndex);
    }
};


string chessBoard::boardToFen(){
    return " ";
};

void chessBoard::printBoard(){
    char board[8][8];

    for(int i = 7; i >= 0; i--){
        for(int j = 0; j < 8; j++){
            int index = (i*8 + j);

            if(((bitboardArray[2] >> index) & 1) == 1){
                board[i][j] = 'R';
            }else if(((bitboardArray[0] >> index) & 1) == 1){
                board[i][j] = 'B';
            }else if(((bitboardArray[4] >> index) & 1) == 1){
                board[i][j] = 'Q';
            }else if(((bitboardArray[8] >> index) & 1) == 1){
                board[i][j] = 'K';
            }else if(((bitboardArray[10] >> index) & 1) == 1){
                board[i][j] = 'N';
            }else if(((bitboardArray[6] >> index) & 1) == 1){
                board[i][j] = 'P';
            }else if(((bitboardArray[3] >> index) & 1) == 1){
                board[i][j] = 'r';
            }else if(((bitboardArray[1] >> index) & 1) == 1){
                board[i][j] = 'b';
            }else if(((bitboardArray[5] >> index) & 1) == 1){
                board[i][j] = 'q';
            }else if(((bitboardArray[9] >> index) & 1) == 1){
                board[i][j] = 'k';
            }else if(((bitboardArray[11] >> index) & 1) == 1){
                board[i][j] = 'n';
            }else if(((bitboardArray[7] >> index) & 1) == 1){
                board[i][j] = 'p';
            }else{
                board[i][j] = '-';
            }
            cout << board[i][j];
        }

        cout << endl;
    }
}