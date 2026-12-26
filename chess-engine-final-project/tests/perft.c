// perft: count every legal move sequence to a fixed depth and compare the
// totals with published reference values. A single wrong rule (castling,
// en passant, pins, check evasion) changes the count.
//
// Reference counts: https://www.chessprogramming.org/Perft_Results
//
// The game always promotes to a queen, so positions and depths are chosen to
// contain no promotions.

#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "../chess_logic.h"

static PieceType piece_from_char(char c) {
    switch (tolower((unsigned char)c)) {
        case 'p': return PAWN;
        case 'n': return KNIGHT;
        case 'b': return BISHOP;
        case 'r': return ROOK;
        case 'q': return QUEEN;
        default:  return KING;
    }
}

// Load the board, side to move, castling and en passant fields of a FEN string.
static void load_fen(GameState *game, const char *fen) {
    init_game(game);
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            game->board[r][c].type = NONE;
            game->board[r][c].color = NO_COLOR;
            game->board[r][c].hasMoved = true;
        }
    }

    int row = 0, col = 0;
    for (; *fen && *fen != ' '; fen++) {
        if (*fen == '/') {
            row++;
            col = 0;
        } else if (isdigit((unsigned char)*fen)) {
            col += *fen - '0';
        } else {
            Piece *p = &game->board[row][col++];
            p->type = piece_from_char(*fen);
            p->color = isupper((unsigned char)*fen) ? WHITE : BLACK;
            // A pawn may double-step only from its starting row.
            p->hasMoved = !(p->type == PAWN && row == (p->color == WHITE ? 6 : 1));
        }
    }

    char side = 'w', castling[8] = "-", ep[4] = "-";
    sscanf(fen, " %c %7s %3s", &side, castling, ep);
    game->turn = side == 'w' ? WHITE : BLACK;

    if (strchr(castling, 'K')) game->board[7][4].hasMoved = game->board[7][7].hasMoved = false;
    if (strchr(castling, 'Q')) game->board[7][4].hasMoved = game->board[7][0].hasMoved = false;
    if (strchr(castling, 'k')) game->board[0][4].hasMoved = game->board[0][7].hasMoved = false;
    if (strchr(castling, 'q')) game->board[0][4].hasMoved = game->board[0][0].hasMoved = false;

    if (ep[0] != '-') {
        game->en_passant_col = ep[0] - 'a';
        game->en_passant_row = '8' - ep[1];
    }
}

static long perft(const GameState *game, int depth) {
    if (depth == 0) return 1;
    long nodes = 0;
    for (int from = 0; from < 64; from++) {
        if (game->board[from / 8][from % 8].color != game->turn) continue;
        for (int to = 0; to < 64; to++) {
            GameState next = *game;
            if (move_piece(&next, from / 8, from % 8, to / 8, to % 8))
                nodes += perft(&next, depth - 1);
        }
    }
    return nodes;
}

typedef struct {
    const char *name;
    const char *fen;
    int depth;
    long expected;
} Case;

int main(void) {
    const char *start = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq -";
    const char *kiwipete = "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq -";
    const char *endgame = "8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - -";
    const char *castle = "rn2k3/8/8/8/8/8/8/RN2K3 w Qq -";
    const Case cases[] = {
        {"start position", start, 1, 20},
        {"start position", start, 2, 400},
        {"start position", start, 3, 8902},
        {"start position", start, 4, 197281},
        {"kiwipete (castling, pins)", kiwipete, 1, 48},
        {"kiwipete (castling, pins)", kiwipete, 2, 2039},
        {"kiwipete (castling, pins)", kiwipete, 3, 97862},
        {"rook endgame (en passant)", endgame, 1, 14},
        {"rook endgame (en passant)", endgame, 2, 191},
        {"rook endgame (en passant)", endgame, 3, 2812},
        {"rook endgame (en passant)", endgame, 4, 43238},
        // Counted by hand: 7 rook + 3 knight + 5 king moves. Castling is blocked by b1.
        {"castling with b1 occupied", castle, 1, 15},
    };

    int failed = 0;
    for (size_t i = 0; i < sizeof cases / sizeof cases[0]; i++) {
        GameState game;
        load_fen(&game, cases[i].fen);
        long got = perft(&game, cases[i].depth);
        bool ok = got == cases[i].expected;
        failed += !ok;
        printf("%s  %-28s depth %d: %ld (expected %ld)\n", ok ? "ok  " : "FAIL",
               cases[i].name, cases[i].depth, got, cases[i].expected);
    }
    printf("%d failed\n", failed);
    return failed != 0;
}
