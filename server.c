#include "main.h"

char prevMoves[16][8];
int turns;

Type endType = NONE;

int enPassantRow = -1;
int enPassantCol = -1;

int min(int a, int b) {
    return (a < b) ? a : b;
}

int max(int a, int b) {
    return (a > b) ? a : b;
}

int abs(int a) {
    return a < 0 ? -a : a;
}

int setup() {

    isP1Turn = true;

    for (int i = 0; i < 16; i ++) {
        strcpy(prevMoves[i], "       ");
    }

    for (int row = 0; row < ROWS; row ++) {
        for (int col = 0; col < COLS; col ++) {
            gameBoard[row][col].hasBeenTouched = false;

            if (row >= 6) {
                gameBoard[row][col].type = WHITE;
            }
            else if (row <= 1) {
                gameBoard[row][col].type = BLACK;
            }
            else {
                gameBoard[row][col].type = NONE;
            }

            if ((row == 1) || (row == 6)) {
                gameBoard[row][col].piece = PAWN;
            }
            else 
            if ((row == 0) || (row == 7)) {
                if ((col == 0) || (col == 7)) {
                    gameBoard[row][col].piece = ROOK;
                }
                if ((col == 1) || (col == 6)) {
                    gameBoard[row][col].piece = KNIGHT;
                }
                if ((col == 2) || (col == 5)) {
                    gameBoard[row][col].piece = BISHOP;
                }
            }
            else {
                gameBoard[row][col].piece = EMPTY;
            }
        }
    }

    gameBoard[0][3].piece = QUEEN;
    gameBoard[0][4].piece = KING;

    gameBoard[7][3].piece = QUEEN;
    gameBoard[7][4].piece = KING;

    draw();

    return 0;
}

Type testWin(Type player) {
    return NONE;
}

int testMove(Piece piece, Type player, int tarRow, int tarCol, int testRow, int testCol, bool isEdge) {
    if ((gameBoard[testRow][testCol].piece == piece) && 
        (gameBoard[testRow][testCol].type == player)) {

        gameBoard[tarRow][tarCol] = gameBoard[testRow][testCol];
        gameBoard[tarRow][tarCol].hasBeenTouched = true;

        gameBoard[testRow][testCol].piece = EMPTY;
        gameBoard[testRow][testCol].type = NONE;

        return 1;
    }
    else if ((gameBoard[testRow][testCol].piece != EMPTY) || isEdge) {
        return 2;
    }

    return 0;
}

int kingSideCastle(Type player) {
    if (!gameBoard[(player == WHITE) ? 7 : 0][4].hasBeenTouched && 
        !gameBoard[(player == WHITE) ? 7 : 0][7].hasBeenTouched && 
        gameBoard[(player == WHITE) ? 7 : 0][5].piece == EMPTY && 
        gameBoard[(player == WHITE) ? 7 : 0][6].piece == EMPTY) {

        // Move King to g-file (col 6)
        gameBoard[(player == WHITE) ? 7 : 0][6] = gameBoard[(player == WHITE) ? 7 : 0][4];
        gameBoard[(player == WHITE) ? 7 : 0][6].hasBeenTouched = true;
        gameBoard[(player == WHITE) ? 7 : 0][4].piece = EMPTY;
        gameBoard[(player == WHITE) ? 7 : 0][4].type = NONE;

        // Move Rook to f-file (col 5)
        gameBoard[(player == WHITE) ? 7 : 0][5] = gameBoard[(player == WHITE) ? 7 : 0][7];
        gameBoard[(player == WHITE) ? 7 : 0][5].hasBeenTouched = true;
        gameBoard[(player == WHITE) ? 7 : 0][7].piece = EMPTY;
        gameBoard[(player == WHITE) ? 7 : 0][7].type = NONE;
    }
    else {
        draw();
        printf("\033[31mInvalid Move!\033[0m\n");
        return 1;
    }

    char log[8];
    sprintf(log, "  o-o  ");
    int slot = (player == WHITE) ? (turns % 8) * 2 : ((turns % 8) * 2) + 1;
    strcpy(prevMoves[slot], log);

    if (player == BLACK) turns ++;

    draw();

    return 0;
}

int queenSideCastle(Type player) {
    if (!gameBoard[(player == WHITE) ? 7 : 0][4].hasBeenTouched && 
        !gameBoard[(player == WHITE) ? 7 : 0][0].hasBeenTouched && 
        gameBoard[(player == WHITE) ? 7 : 0][1].piece == EMPTY && 
        gameBoard[(player == WHITE) ? 7 : 0][2].piece == EMPTY && 
        gameBoard[(player == WHITE) ? 7 : 0][3].piece == EMPTY) {

        // Move King to g-file (col 6)
        gameBoard[(player == WHITE) ? 7 : 0][2] = gameBoard[(player == WHITE) ? 7 : 0][4];
        gameBoard[(player == WHITE) ? 7 : 0][2].hasBeenTouched = true;
        gameBoard[(player == WHITE) ? 7 : 0][4].piece = EMPTY;
        gameBoard[(player == WHITE) ? 7 : 0][4].type = NONE;

        // Move Rook to f-file (col 5)
        gameBoard[(player == WHITE) ? 7 : 0][3] = gameBoard[(player == WHITE) ? 7 : 0][7];
        gameBoard[(player == WHITE) ? 7 : 0][3].hasBeenTouched = true;
        gameBoard[(player == WHITE) ? 7 : 0][0].piece = EMPTY;
        gameBoard[(player == WHITE) ? 7 : 0][0].type = NONE;
    }
    else {
        printf("\033[31mInvalid Move!\033[0m\n");
        return 1;
    }

    char log[8];
    sprintf(log, " o-o-o ");
    int slot = (player == WHITE) ? (turns % 8) * 2 : ((turns % 8) * 2) + 1;
    strcpy(prevMoves[slot], log);

    if (player == BLACK) turns ++;

    draw();

    return 0;
}

int moveKing(Type player, int row, int col) {
    bool tookPiece = false;

    bool moved = false;

    if (gameBoard[row][col].type != player) {
        for(int r = -1; r < 2 && !moved; r ++) {
            for (int c = -1; c < 2; c ++) {
                int nr = row + r;
                int nc = col + c;

                if (nr >= 0 && nr < 8 && nc >= 0 && nc < 8) {
                    if ((gameBoard[nr][nc].piece == KING) && (gameBoard[nr][nc].type == player)) {
                        if (gameBoard[row][col].piece != EMPTY) {
                            tookPiece = true;
                        }

                        gameBoard[row][col] = gameBoard[nr][nc];
                        gameBoard[row][col].hasBeenTouched = true;

                        gameBoard[nr][nc].piece = EMPTY;
                        gameBoard[nr][nc].type = NONE;

                        moved = true;
                        break;
                    }
                }
                else {
                    return 1;
                }
            }
        }
    }
    else {
        draw();
        printf("\033[31mInvalid Move!\033[0m\n");
        return 1;
    }

    char log[18];
    sprintf(log, " %s%c%d  ", (tookPiece ? "Kx" : " K"), 'a' + col, (8 - row));
    int slot = (player == WHITE) ? (turns % 8) * 2 : ((turns % 8) * 2) + 1;
    strcpy(prevMoves[slot], log);

    if (player == BLACK) turns ++;

    draw();

    return 0;
}

int moveQueen(Type player, int row, int col) {
    bool tookPiece = false;

    bool found = false;

    if (gameBoard[row][col].type != player) {
        if (gameBoard[row][col].piece != EMPTY) {
            tookPiece = true;
        }

        for (int c = col + 1; c < COLS && !found; c ++) {
            int test = testMove(ROOK, player, row, col, row, c, (c == COLS - 1));

            if (test == 1) {
                found = true;
            }
            else if (test == 2) {
                break;
            }
        }

        for (int c = col - 1; c >= 0 && !found; c --) {
            int test = testMove(ROOK, player, row, col, row, c, (c == 0));

            if (test == 1) {
                found = true;
            }
            else if (test == 2) {
                break;
            }
        }

        for (int r = row + 1; r < ROWS && !found; r ++) {
            int test = testMove(ROOK, player, row, col, r, col, (r == ROWS - 1));

            if (test == 1) {
                found = true;
            }
            else if (test == 2) {
                break;
            }
        }

        for (int r = row - 1; r >= 0 && !found; r --) {
            int test = testMove(ROOK, player, row, col, r, col, (r == 0));

            if (test == 1) {
                found = true;
            }
            else if (test == 2) {
                break;
            }
        }

        for (int i = 1; i < (8 - max(row, col)) && !found; i ++) {
            int test = testMove(BISHOP, player, row, col, row + i, col + i, (i == max(7 - row, 7 - col)));

            if (test == 1) {
                found = true;
            }
            else if (test == 2) {
                break;
            }
        }

        for (int i = 1; i < max(8 - row, col) && !found; i ++) {
            int test = testMove(BISHOP, player, row, col, row + i, col - i, (i == max(7 - row, col)));

            if (test == 1) {
                found = true;
            }
            else if (test == 2) {
                break;
            }
        }

        for (int i = 1; i < max(row, 8 - col) && !found; i ++) {
            int test = testMove(BISHOP, player, row, col, row - i, col + i, (i == max(row, 7 - col)));

            if (test == 1) {
                found = true;
            }
            else if (test == 2) {
                break;
            }
        }

        for (int i = 1; i < max(row, col) && !found; i ++) {
            int test = testMove(BISHOP, player, row, col, row - i, col - i, (i == max(row, col)));

            if (test == 1) {
                found = true;
            }
            else if (test == 2) {
                break;
            }
        }
    }
    else {
        draw();
        
        printf("\033[31mInvalid Move!\033[0m\n");
        
        return 1;
    }

    if (!found) {
        draw();
        
        printf("\033[31mInvalid Move!\033[0m\n");
        
        return 1;
    }

    char log[18];
    sprintf(log, " %s%c%d  ", (tookPiece ? "Qx" : " Q"), 'a' + col, (8 - row));
    int slot = (player == WHITE) ? (turns % 8) * 2 : ((turns % 8) * 2) + 1;
    strcpy(prevMoves[slot], log);

    if (player == BLACK) turns ++;

    draw();

    return 0;
}

int moveRook(Type player, int row, int col) {
    bool tookPiece = false;

    bool found = false;

    if (gameBoard[row][col].type != player) {
        if (gameBoard[row][col].piece != EMPTY) {
            tookPiece = true;
        }

        for (int c = col + 1; c < COLS && !found; c ++) {
            int test = testMove(ROOK, player, row, col, row, c, (c == COLS - 1));

            if (test == 1) {
                found = true;
            }
            else if (test == 2) {
                break;
            }
        }

        for (int c = col - 1; c >= 0 && !found; c --) {
            int test = testMove(ROOK, player, row, col, row, c, (c == 0));

            if (test == 1) {
                found = true;
            }
            else if (test == 2) {
                break;
            }
        }

        for (int r = row + 1; r < ROWS && !found; r ++) {
            int test = testMove(ROOK, player, row, col, r, col, (r == ROWS - 1));

            if (test == 1) {
                found = true;
            }
            else if (test == 2) {
                break;
            }
        }

        for (int r = row - 1; r >= 0 && !found; r --) {
            int test = testMove(ROOK, player, row, col, r, col, (r == 0));

            if (test == 1) {
                found = true;
            }
            else if (test == 2) {
                break;
            }
        }
    }
    else {
        draw();
        
        printf("\033[31mInvalid Move!\033[0m\n");
        
        return 1;
    }

    if (!found) {
        draw();
        
        printf("\033[31mInvalid Move!\033[0m\n");
        
        return 1;
    }

    char log[18];
    sprintf(log, " %s%c%d  ", (tookPiece ? "Rx" : " R"), 'a' + col, (8 - row));
    int slot = (player == WHITE) ? (turns % 8) * 2 : ((turns % 8) * 2) + 1;
    strcpy(prevMoves[slot], log);

    if (player == BLACK) turns ++;

    draw();

    return 0;
}

int moveBishop(Type player, int row, int col) {
    bool tookPiece = false;

    bool found = false;

    if (gameBoard[row][col].type != player) {
        if (gameBoard[row][col].piece != EMPTY) {
            tookPiece = true;
        }

        for (int i = 1; i < (8 - max(row, col)) && !found; i ++) {
            int test = testMove(BISHOP, player, row, col, row + i, col + i, (i == max(7 - row, 7 - col)));

            if (test == 1) {
                found = true;
            }
            else if (test == 2) {
                break;
            }
        }

        for (int i = 1; i < max(8 - row, col) && !found; i ++) {
            int test = testMove(BISHOP, player, row, col, row + i, col - i, (i == max(7 - row, col)));

            if (test == 1) {
                found = true;
            }
            else if (test == 2) {
                break;
            }
        }

        for (int i = 1; i < max(row, 8 - col) && !found; i ++) {
            int test = testMove(BISHOP, player, row, col, row - i, col + i, (i == max(row, 7 - col)));

            if (test == 1) {
                found = true;
            }
            else if (test == 2) {
                break;
            }
        }

        for (int i = 1; i < max(row, col) && !found; i ++) {
            int test = testMove(BISHOP, player, row, col, row - i, col - i, (i == max(row, col)));

            if (test == 1) {
                found = true;
            }
            else if (test == 2) {
                break;
            }
        }
    }
    else {
        draw();
        
        printf("\033[31mInvalid Move!\033[0m\n");
        
        return 1;
    }

    if (!found) {
        draw();
        
        printf("\033[31mInvalid Move!\033[0m\n");
        
        return 1;
    }

    char log[18];
    sprintf(log, " %s%c%d  ", (tookPiece ? "Bx" : " B"), 'a' + col, (8 - row));
    int slot = (player == WHITE) ? (turns % 8) * 2 : ((turns % 8) * 2) + 1;
    strcpy(prevMoves[slot], log);

    if (player == BLACK) turns ++;

    draw();

    return 0;
}

int moveKnight(Type player, int row, int col) {
    bool tookPiece = false;
    bool found = false;

    int moves[8][2] = {
        {-2, -1}, {-2,  1},
        {-1, -2}, {-1,  2},
        { 1, -2}, { 1,  2},
        { 2, -1}, { 2,  1}
    };

    if (gameBoard[row][col].type != player) {

        if (gameBoard[row][col].piece != EMPTY) {
            tookPiece = true;
        }

        for (int i = 0; i < 8; i ++) {
            int r = row + moves[i][0];
            int c = col + moves[i][1];

            if (r >= 0 && r < 8 && c >= 0 && c < 8) {
                if ((gameBoard[r][c].piece == KNIGHT) &&
                    (gameBoard[r][c].type == player)) {

                    gameBoard[row][col] = gameBoard[r][c];
                    gameBoard[row][col].hasBeenTouched = true;

                    gameBoard[r][c].piece = EMPTY;
                    gameBoard[r][c].type = NONE;

                    found = true;
                    break;
                }
            }
        }
    }
    else {
        draw();
        
        printf("\033[31mInvalid Move!\033[0m\n");
        
        return 1;
    }

    if (!found) {
        draw();
        
        printf("\033[31mInvalid Move!\033[0m\n");
        
        return 1;
    }

    char log[18];
    sprintf(log, " %s%c%d  ", (tookPiece ? "Nx" : " N"), 'a' + col, (8 - row));
    int slot = (player == WHITE) ? (turns % 8) * 2 : ((turns % 8) * 2) + 1;
    strcpy(prevMoves[slot], log);

    if (player == BLACK) turns ++;

    draw();

    return 0;
}

int movePawn(Type player, int row, int col) {
    bool tookPiece = false;
    
    int dir = (player == WHITE) ? 1 : -1;

    if ((gameBoard[row + dir][col].piece == PAWN) && (gameBoard[row + dir][col].type == player) && (gameBoard[row][col].piece == EMPTY)) {
        gameBoard[row][col] = gameBoard[row + dir][col];
        gameBoard[row][col].hasBeenTouched = true;

        gameBoard[row + dir][col].piece = EMPTY;
        gameBoard[row + dir][col].type = NONE;
    }
    else if (!gameBoard[row + (dir * 2)][col].hasBeenTouched && (gameBoard[row + (dir * 2)][col].piece == PAWN) && (gameBoard[row][col].piece == EMPTY)) {
        if (gameBoard[row + dir][col].piece == EMPTY) {

            gameBoard[row][col] = gameBoard[row + (dir * 2)][col];
            gameBoard[row][col].hasBeenTouched = true;

            gameBoard[row + (dir * 2)][col].piece = EMPTY;
            gameBoard[row + (dir * 2)][col].type = NONE;

            enPassantRow = row + dir;
            enPassantCol = col;
        }
    }
    else if ((col > 0) && (gameBoard[row + dir][col - 1].piece == PAWN) && (gameBoard[row + dir][col - 1].type == player) && (gameBoard[row][col].type != player)) {
        gameBoard[row][col] = gameBoard[row + dir][col - 1];
        gameBoard[row][col].hasBeenTouched = true;

        gameBoard[row + dir][col - 1].piece = EMPTY;
        gameBoard[row + dir][col - 1].type = NONE;

        tookPiece = true;
    }
    else if ((col < 7) && (gameBoard[row + dir][col + 1].piece == PAWN) && (gameBoard[row + dir][col + 1].type == player) && (gameBoard[row][col].type != player)) {
        gameBoard[row][col] = gameBoard[row + dir][col + 1];
        gameBoard[row][col].hasBeenTouched = true;

        gameBoard[row + dir][col + 1].piece = EMPTY;
        gameBoard[row + dir][col + 1].type = NONE;

        tookPiece = true;
    }
    else if ((row == enPassantRow) && (col == enPassantCol)) {
        int pawnRow = row - dir;

        int fromRow = row + dir;

        if ((gameBoard[fromRow][col].piece == PAWN) &&
            (gameBoard[fromRow][col].type == player)) {

            gameBoard[row][col] = gameBoard[fromRow][col];
            gameBoard[row][col].hasBeenTouched = true;

            gameBoard[fromRow][col].piece = EMPTY;
            gameBoard[fromRow][col].type = NONE;

            gameBoard[pawnRow][col].piece = EMPTY;
            gameBoard[pawnRow][col].type = NONE;

            tookPiece = true;
        }
    }
    else {
        draw();
        
        printf("\033[31mInvalid Move!\033[0m\n");
        
        return 1;
    }

    if (row == (player == WHITE ? 0 : 7)) {
        printf("Promote Pawn to (Q, R, B, N): ");
        char scanner[2];
        scanf("%s", scanner);

        switch (scanner[0])
        {
        case 'Q':
            gameBoard[row][col].piece = QUEEN;
            break;

        case 'R':
            gameBoard[row][col].piece = ROOK;
            break;

        case 'B':
            gameBoard[row][col].piece = BISHOP;
            break;

        case 'N':
            gameBoard[row][col].piece = KNIGHT;
            break;
        
        default:
            break;
        }
    }

    if (!(row == enPassantRow && col == enPassantCol)) {
    enPassantRow = -1;
    enPassantCol = -1;
}

    char log[18];
    sprintf(log, "  %c%c%d  ", (tookPiece ? 'x' : ' '), 'a' + col, (8 - row));
    int slot = (player == WHITE) ? (turns % 8) * 2 : ((turns % 8) * 2) + 1;
    strcpy(prevMoves[slot], log);

    if (player == BLACK) turns ++;

    draw();

    return 0;
}

int move(char* arr, Type player) {
    int row = 8 - (arr[2] - '0');
    int col = arr[1] - 'a';

    if (strcmp(arr, "o-o") == 0) {
        return kingSideCastle(player);
    } 
    else if (strcmp(arr, "o-o-o") == 0) {
        return queenSideCastle(player);
    }

    switch (arr[0])
    {
    case 'K':
        return moveKing(player, row, col); 
        break;

    case 'Q':
        return moveQueen(player, row, col);
        break;

    case 'R':
        return moveRook(player, row, col);
        break;

    case 'B':
        return moveBishop(player, row, col);
        break;

    case 'N':
        return moveKnight(player, row, col);
        break;
    
    default:
        {
            row = 8 - (arr[1] - '0');
            col = arr[0] - 'a';
            return movePawn(player, row, col);
        }
        break;
    }

    return 0;
}

int main() { 
    setup();

    while (1)
    {
        printf(isP1Turn ? "\033[34mPlayer 1's\033[0m turn!\n": "\033[33mPlayer 2's\033[0m turn!\n");
        printf("Move piece: ");
        char scanner[10];
        scanf("%s", scanner);

        if (move(scanner, isP1Turn ? WHITE : BLACK) == 0) {
            isP1Turn = !isP1Turn;
        }

        endType = testWin(!isP1Turn);

        if (endType != NONE) {
            break;
        }
    }
    draw();

    printf((endType == WHITE) ? "\033[34mPlayer 1\033[0m WON!\n": "\033[33mPlayer 2\033[0m WON!\n");

    return 0;
}