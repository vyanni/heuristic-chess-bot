#include "MoveGen.h"
#include "MagicCalculation.cpp"

uint64_t MoveGenerator::getPawnBitBoard(int pos, chessBoard board){
    uint64_t currentPawn = (1ull << pos);
    uint64_t pawnAttack;

    if(board.getisWhitetoPlay() == true && board.getRank(pos) == 2){
        pawnAttack = (currentPawn << 8) | (currentPawn << 16);
    }else if(board.getisWhitetoPlay() == true && board.getRank(pos) > 2 && board.getRank(pos) < 8){
        pawnAttack = (currentPawn << 8);
    }else if(board.getisWhitetoPlay() == true && board.getRank(pos) > 2 && board.getRank(pos) < 8 && board.getEnPassant() == true){
        pawnAttack = (currentPawn << 8) | (currentPawn << 7);
    }else if(board.getisWhitetoPlay() == false && board.getRank(pos) < 7 && board.getRank(pos) > 1){
        pawnAttack = (currentPawn >> 8);
    }else if(board.getisWhitetoPlay() == false && board.getRank(pos) < 7 && board.getRank(pos) > 1 && board.getEnPassant() == true){
        pawnAttack = (currentPawn >> 8) | (currentPawn >> 7);
    }else if(board.getisWhitetoPlay() == false && board.getRank(pos) == 7){
        pawnAttack = (currentPawn >> 8) | (currentPawn >> 16);
    }

    return pawnAttack;
};

uint64_t MoveGenerator::getKnightBitBoard(int pos, chessBoard board){
    uint64_t currentKnight = (1ull << pos);

    uint64_t knightAttack = 
        ((currentKnight  >> 6 | currentKnight  << 10) & ~(board.bitboardFile('A') + board.bitboardFile('B'))) |
        ((currentKnight  << 6 | currentKnight  >> 10) & ~(board.bitboardFile('G') + board.bitboardFile('H'))) |
        ((currentKnight  >> 15 | currentKnight  << 17) & ~board.bitboardFile('A')) |
        ((currentKnight  << 15 | currentKnight  >> 17) & ~board.bitboardFile('H'));
    
    return knightAttack;
};

uint64_t MoveGenerator::getKingBitBoard(int pos){
    uint64_t kingPos = (1ull << pos);
    uint64_t kingAttack = 
        (kingPos >> 1) | (kingPos << 1) | 
        (kingPos << 7) | (kingPos << 8) | (kingPos << 9) | 
        (kingPos >> 7) | (kingPos >> 8) | (kingPos >> 9);

    //if()

    return kingAttack;
};

uint64_t MoveGenerator::getBishopBitBoard(int pos){
    bishopMovesBlockers
};

uint64_t MoveGenerator::getRookBitBoard(){

};
uint64_t MoveGenerator::getQueenBitBoard(){

};

void MoveGenerator::isLegal(){

};

void MoveGenerator::MoveCreator(){

};