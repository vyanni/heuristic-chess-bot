#ifndef MOVE_H
#define MOVE_H

struct Move{
    int pieceIndex; //Type of piece and index in bitboard array
    int capturedPieceIndex;

    int startingSquareIndex;
    int endingSquareIndex;

    int prioritySearch;
    int evaluation;

    bool isCapture;
    bool isPromotion;
    bool isCastle;
    bool isEnPassant;
    bool isPawnTwoUp;
};

#endif