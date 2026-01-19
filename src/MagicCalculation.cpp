using namespace std;
#include <array>
#include <iostream>
#include "Board.h"

void bitBoardPrint(uint64_t bitboard){
    for(int i = 7; i >= 0; i--){
        for(int j = 0; j < 8; j++){
            cout << (bitboard >> (i*8 + j) & 1);
        }
        cout << endl;
    }
};

uint64_t movesOrthogonal(int pos){
    uint64_t orthogonalAttacks = 0;

    int rank = (pos / 8);
    int file = (pos % 8);

    for(int i = rank + 1; i < 7; i++){orthogonalAttacks |= (1ull << (i * 8 + file));}
    for(int i = rank - 1; i > 0; i--){orthogonalAttacks |= (1ull << (i * 8 + file));}
    for(int i = file + 1; i < 7; i++){orthogonalAttacks |= (1ull << (rank * 8 + i));}
    for(int i = file - 1; i > 0; i--){orthogonalAttacks |= (1ull << (rank * 8 + i));}

    return orthogonalAttacks;
};

uint64_t movesDiagonal(int pos){
    uint64_t diagonalAttacks = 0;

    int rank = (pos / 8);
    int file = (pos % 8);

    for(int j = file - 1, i = rank + 1; j > 0 && i < 7; j--, i++){diagonalAttacks |= (1ull << (i * 8 + j));}
    for(int j = file - 1, i = rank - 1; j > 0 && i > 0; j--, i--){diagonalAttacks |= (1ull << (i * 8 + j));}
    for(int j = file + 1, i = rank - 1; j < 7 && i > 0; j++, i--){diagonalAttacks |= (1ull << (i * 8 + j));}
    for(int j = file + 1, i = rank + 1; j < 7 && i < 7; j++, i++){diagonalAttacks |= (1ull << (i * 8 + j));}

    return diagonalAttacks;
};

uint64_t blockerMovesDiagonal(int pos, uint64_t blockerBoard){
    uint64_t blockerMovesDiagonal = 0;

    int rank = (pos / 8);
    int file = (pos % 8);

    for(int j = file - 1, i = rank + 1; j >= 0 && i <= 7; j--, i++){
        if (((blockerBoard >> (i * 8 + j)) & 1)) {
            blockerMovesDiagonal |= (1ull << (i * 8 + j));
            break;
        }   
        blockerMovesDiagonal |= (1ull << (i * 8 + j));
    }

    for(int j = file - 1, i = rank - 1; j >= 0 && i >= 0; j--, i--){
        if (((blockerBoard >> (i * 8 + j)) & 1)) {
            blockerMovesDiagonal |= (1ull << (i * 8 + j));
            break;
        }   
        blockerMovesDiagonal |= (1ull << (i * 8 + j));
    }

    for(int j = file + 1, i = rank - 1; j <= 7 && i >= 0; j++, i--){
        if (((blockerBoard >> (i * 8 + j)) & 1)) {
            blockerMovesDiagonal |= (1ull << (i * 8 + j));
            break;
        }   
        blockerMovesDiagonal |= (1ull << (i * 8 + j));
    }

    for(int j = file + 1, i = rank + 1; j <= 7 && i <= 7; j++, i++){
        if (((blockerBoard >> (i * 8 + j)) & 1)) {
            blockerMovesDiagonal |= (1ull << (i * 8 + j));
            break;
        }   
        blockerMovesDiagonal |= (1ull << (i * 8 + j));
    }

    return blockerMovesDiagonal;
};

uint64_t blockerMovesOrthogonal(int pos, uint64_t blockerBoard){
    uint64_t blockerMovesOrthogonal = 0;

    int rank = (pos / 8);
    int file = (pos % 8);

    for(int i = rank + 1; i <= 7; i++){
        blockerMovesOrthogonal |= (1ull << (i * 8 + file));
        if(((blockerBoard >> (i * 8 + file)) & 1)) break;
    }

    for(int i = rank - 1; i >= 0; i--){
        blockerMovesOrthogonal |= (1ull << (i * 8 + file));
        if(((blockerBoard >> (i * 8 + file)) & 1)) break;
    }

    for(int i = file + 1; i <= 7; i++){
        blockerMovesOrthogonal |= (1ull << (rank * 8 + i));
        if(((blockerBoard >> (rank * 8 + i)) & 1)) break;
    }

    for(int i = file - 1; i >= 0; i--){
        blockerMovesOrthogonal |= (1ull << (rank * 8 + i));
        if(((blockerBoard >> (rank * 8 + i)) & 1)) break;
    }

    return blockerMovesOrthogonal;
};

array<array<uint64_t, 4096>, 64> rookBlockers(const array<uint64_t, 64> &magicArray, const array<uint8_t, 64> &shiftArray){
    array<array<uint64_t, 4096>, 64> allRookBlockers = {0};

    for(int i = 0; i < 64; i++){
        uint64_t currentRookMoves = movesOrthogonal(i);

        array<uint8_t, 12> movementSquares = {0};
        int moveCounter = 0;
        for(int j = 0; j < 64; j++){
            if(((currentRookMoves >> j) & 1)){
                movementSquares[moveCounter++] = j;
            }
        }

        int rookMovesPermutation = (1 << moveCounter);

        for(int j = 0; j < rookMovesPermutation; j++){
            uint64_t currentBlockerBoard = 0;

            for(int q = 0; q < moveCounter; q++){
                uint64_t currentBit = (j >> q) & 1;
                currentBlockerBoard |= (currentBit << movementSquares[q]);
            }

            uint64_t blockerMoves = blockerMovesOrthogonal(i, currentBlockerBoard);
            uint64_t finalMask = currentBlockerBoard & currentRookMoves;
            int index = (finalMask * magicArray[i]) >> (shiftArray[i]);

            allRookBlockers[i][index] = blockerMoves;
        }
    }

    return allRookBlockers;
};

array<array<uint64_t, 512>, 64> bishopBlockers(const array<uint64_t, 64> &magicArray, const array<uint8_t, 64> &shiftArray){
    array<array<uint64_t, 512>, 64> allBishopBlockers = {0};

    for(int i = 0; i < 64; i++){
        uint64_t currentBishopMoves = movesDiagonal(i);

        array<uint8_t, 14> movementSquares;
        int moveCounter = 0;
        for(int j = 0; j < 64; j++){
            if(((currentBishopMoves >> j) & 1) && (j != i)){
                movementSquares[moveCounter++] = j;
            }
        }

        int bishopMovesPermutation = 1 << moveCounter; 

        for(int j = 0; j < bishopMovesPermutation; j++){
            uint64_t currentBlockerBoard = 0;

            for(int q = 0; q < moveCounter; q++){
                uint64_t currentBit = (j >> q) & 1;
                currentBlockerBoard |= currentBit << movementSquares[q];
            }

            uint64_t blockerMoves = blockerMovesDiagonal(i, currentBlockerBoard);
            uint64_t finalMask = currentBlockerBoard & currentBishopMoves;
            int index = (finalMask * magicArray[i]) >> (shiftArray[i]);
            
            allBishopBlockers[i][index] = blockerMoves;
        }
    }

    return allBishopBlockers;
};