#ifndef CHESS_GAME_H
#define CHESS_GAME_H

#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define ROWS 8
#define COLS 8

typedef enum {
    EMPTY,
    PAWN,
    ROOK,
    KNIGHT,
    BISHOP,
    QUEEN,
    KING
} Piece;

typedef enum {
    NONE,
    WHITE,
    BLACK
} Type;

typedef struct {
    bool hasBeenTouched;
    Type type;
    Piece piece;
} Cell;

/* Game state you may want to inspect in tests */
extern Cell gameBoard[ROWS][COLS];
extern Type endType;
extern char prevMoves[16][8];
extern int turns;
extern bool isP1Turn;

/* Core API */
int setup(void);
int draw(void);
int move(char* arr, Type player);

#ifdef UNIT_TEST
void test_clear_board(void);
void test_place_piece(int row, int col, Piece piece, Type type, bool touched);
#endif

#endif