#include "main.h"

Cell gameBoard[ROWS][COLS];

bool isP1Turn = true;

// Game
void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

int draw() {
    
    clearScreen();

    printf(" ╔════════════════╗    ╔═  \033[34mP1\033[0m ═╦═  \033[33mP2\033[0m ═╗\n");

    for (int row = 0; row < ROWS; row ++) {
        printf("%d║", 8 - row);
        for (int col = 0; col < COLS; col ++) {
            char tmp[42] = "";

            // strcat(tmp, gameBoard[row][col].type == WHITE ? ";37m" : ";30m");
            strcat(tmp, ((col + row) % 2 == 0) ? "\033[41m" : "\033[40m");

            
            switch (gameBoard[row][col].piece)
            {
            case PAWN:
                strcat(tmp, (gameBoard[row][col].type == BLACK) ? "♙ " : "♟ ");
                break;

            case ROOK:
                strcat(tmp, (gameBoard[row][col].type == BLACK) ? "♖ " : "♜ ");
                break;

            case KNIGHT:
                strcat(tmp, (gameBoard[row][col].type == BLACK) ? "♘ " : "♞ ");
                break;

            case BISHOP:
                strcat(tmp, (gameBoard[row][col].type == BLACK) ? "♗ " : "♝ ");
                break;

            case QUEEN:
                strcat(tmp, (gameBoard[row][col].type == BLACK) ? "♕ " : "♛ ");
                break;

            case KING:
                strcat(tmp, (gameBoard[row][col].type == BLACK) ? "♔ " : "♚ ");
                break;
            
            case EMPTY:
            default:
                strcat(tmp, "  ");
                break;
            }

            strcat(tmp, "\033[0m");

            printf("%s",tmp);
        }
        printf("║    ║");
        printf("%s", prevMoves[row * 2]);
        printf("║");
        printf("%s", prevMoves[(row * 2) + 1]);
        printf("║\n");
    }

    printf(" ╚a═b═c═d═e═f═g═h═╝    ╚═══════╩═══════╝\n");

    return 0;
}

