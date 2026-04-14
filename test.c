#include "main.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

/* Helpers */
static int sq_row(int rank) { return 8 - rank; }
static int sq_col(char file) { return file - 'a'; }

static void assert_piece_at(char file, int rank, Piece p, Type t) {
    int r = sq_row(rank), c = sq_col(file);
    assert(gameBoard[r][c].piece == p);
    assert(gameBoard[r][c].type  == t);
}

static void assert_empty_at(char file, int rank) {
    int r = sq_row(rank), c = sq_col(file);
    assert(gameBoard[r][c].piece == EMPTY);
    assert(gameBoard[r][c].type  == NONE);
}

static void do_move(Type player, const char *m) {
    char buf[16] = {0};
    strncpy(buf, m, sizeof(buf) - 1);
    int rc = move(buf, player);
    assert(rc == 0);
}

static void do_move_fail(Type player, const char *m) {
    char buf[16] = {0};
    strncpy(buf, m, sizeof(buf) - 1);
    int rc = move(buf, player);
    assert(rc != 0);
}

/* Tests */

static void test_setup_position(void) {
    setup();

    assert_piece_at('e', 8, KING,  BLACK);
    assert_piece_at('d', 8, QUEEN, BLACK);
    assert_piece_at('e', 1, KING,  WHITE);
    assert_piece_at('d', 1, QUEEN, WHITE);

    for (char f = 'a'; f <= 'h'; f++) {
        assert_piece_at(f, 7, PAWN, BLACK);
        assert_piece_at(f, 2, PAWN, WHITE);
    }
}

static void test_pawn_single_and_double(void) {
    setup();

    do_move(WHITE, "e4");                 // e2->e4
    assert_piece_at('e', 4, PAWN, WHITE);
    assert_empty_at('e', 2);

    do_move(BLACK, "d5");                 // d7->d5
    assert_piece_at('d', 5, PAWN, BLACK);
    assert_empty_at('d', 7);

    // single step afterward
    do_move(WHITE, "e5");                 // e4->e5
    assert_piece_at('e', 5, PAWN, WHITE);
    assert_empty_at('e', 4);
}

static void test_pawn_double_blocked_fails(void) {
    setup();

    // Put a piece in front of pawn (e2 wants to go to e4, but e3 occupied)
    do_move(WHITE, "e3");                 // e2->e3 (single)
    // Now try illegal "e5" double-ish nonsense from start state (should fail)
    do_move_fail(WHITE, "e5");
}

static void test_pawn_capture_diagonal_only(void) {
    setup();

    do_move(WHITE, "e4");
    do_move(BLACK, "d5");

    // Capture diagonally is allowed: e4xd5 by destination "d5"
    do_move(WHITE, "d5");
    assert_piece_at('d', 5, PAWN, WHITE);

    // Pawns cannot capture forward: from d5 trying to "d6" if occupied by enemy piece
    // Create an enemy piece directly in front by moving black pawn to d6 is impossible now (square occupied),
    // so just check forward capture attempt fails in a simpler way:
    setup();
    do_move(WHITE, "e4");
    do_move(BLACK, "e5");                 // blocks
    do_move_fail(WHITE, "e5");            // can't move into occupied square (and can't capture forward)
}

static void test_en_passant(void) {
    setup();

    // Classic en-passant pattern:
    // 1. e4 a6
    // 2. e5 d5
    // 3. exd6 e.p.  (destination is d6 in SAN; in your engine pawn capture uses destination only)
    do_move(WHITE, "e4");
    do_move(BLACK, "a6");

    do_move(WHITE, "e5");
    do_move(BLACK, "d5");                 // sets enPassant square to d6

    do_move(WHITE, "d6");                 // en passant capture
    assert_piece_at('d', 6, PAWN, WHITE);
    assert_empty_at('d', 5);              // captured pawn removed
}

static void test_en_passant_expires_after_one_turn(void) {
    setup();

    do_move(WHITE, "e4");
    do_move(BLACK, "a6");
    do_move(WHITE, "e5");
    do_move(BLACK, "d5");                 // enPassant available now on d6

    // If white does something else first, en passant should no longer be available next move
    do_move(WHITE, "h3");                 // random pawn move

    // Now try the en passant capture anyway; should fail if expiration is implemented
    do_move_fail(WHITE, "d6");
}

static void test_knight_moves_and_captures(void) {
    setup();

    do_move(WHITE, "Nf3");                // g1->f3
    assert_piece_at('f', 3, KNIGHT, WHITE);

    do_move(BLACK, "e5");                 // put something on e5
    // knight from f3 can capture e5 by destination "Ne5" (your engine uses destination)
    do_move(WHITE, "Ne5");
    assert_piece_at('e', 5, KNIGHT, WHITE);
}

static void test_castling_rules_basic(void) {
    setup();

    // Can't castle immediately (pieces block)
    do_move_fail(WHITE, "o-o");
    do_move_fail(WHITE, "o-o-o");

    // Clear for white king-side castle
    do_move(WHITE, "Nf3");
    do_move(BLACK, "a6");
    do_move(WHITE, "e3");
    do_move(BLACK, "a5");
    do_move(WHITE, "Be2");
    do_move(BLACK, "a4");

    do_move(WHITE, "o-o");
    assert_piece_at('g', 1, KING, WHITE);
    assert_piece_at('f', 1, ROOK, WHITE);
}

static void test_promotion_auto_queen_in_tests(void) {
    test_clear_board();

    // Put a white pawn on a7 (rank 7) and promote to a8
    // a7 => row=1, col=0 ; a8 => row=0, col=0
    test_place_piece(1, 0, PAWN, WHITE, true);

    do_move(WHITE, "a8");

    assert_piece_at('a', 8, QUEEN, WHITE);   // UNIT_TEST auto-queen path
}

static void test_en_passant_deterministic(void) {
    test_clear_board();

    // Place kings so the board looks sane (optional for your engine, but good practice)
    test_place_piece(7, 4, KING, WHITE, false); // e1
    test_place_piece(0, 4, KING, BLACK, false); // e8

    // White pawn on e5 (row=3 col=4), black pawn on d7 (row=1 col=3)
    test_place_piece(3, 4, PAWN, WHITE, true);  // e5
    test_place_piece(1, 3, PAWN, BLACK, false); // d7

    // Black plays d5 (double step d7->d5 should set enPassant to d6)
    do_move(BLACK, "d5");
    assert_piece_at('d', 5, PAWN, BLACK);

    // White captures en passant by moving to d6
    do_move(WHITE, "d6");
    assert_piece_at('d', 6, PAWN, WHITE);
    assert_empty_at('d', 5);
}

int main(void) {
    printf("Running chess tests...\n");

    test_setup_position();
    test_pawn_single_and_double();
    test_pawn_double_blocked_fails();
    test_pawn_capture_diagonal_only();
    test_en_passant();
    test_en_passant_deterministic();
    test_en_passant_expires_after_one_turn();
    test_knight_moves_and_captures();
    test_castling_rules_basic();
    test_promotion_auto_queen_in_tests();

    printf("All tests passed.\n");
    return 0;
}