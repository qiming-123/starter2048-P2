#include "board.h"
#include "history.h"
#include "platform.h"
#include "scores.h"
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>

int board[CELL_COUNT] = {};
int score = 0;
bool won = false;
bool lost = false;
int scores[MAX_SCORES];
int score_count = 0;
int *entries = nullptr;
int hist_count = 0;
int hist_capacity = 0;
const char path[] = "highscores.txt";

static int cell_index(int row, int col) {
    return (row * BOARD_SIZE + col);
}

static void board_copy(int *copy, int *paste, int count) {
    for (int i = 0; i < count; i++) {
        paste[i] = copy[i];
    }
}

static void print_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[cell_index(i, j)] != 0) {
                std::cout << std::setw(5) << board[cell_index(i, j)];
            } else {
                std::cout << std::setw(5) << ".";
            }
        }
        std::cout << '\n';
    }
    std::cout << "Score: " << std::setw(6) << score << "  Best: " << std::setw(6)
              << (score_count > 0 ? scores[0] : 0) << "  Undo: " << std::setw(4) << hist_count
              << '\n';
    std::cout << "Arrow/WASD move, U undo, R restart, Q quit";
    std::cout.flush();
}

static void start_game() {
    clear_board(board, CELL_COUNT);
    score = 0;
    won = false;
    lost = false;
    history_free(&entries, &hist_count, &hist_capacity);
    spawn_tile(board, CELL_COUNT);
    spawn_tile(board, CELL_COUNT);
} // 游戏开始

static Move key_to_move(int key) {
    switch (key) {
    case platform::KEY_UP:
    case 'w':
    case 'W':
        return Move::Up;
    case platform::KEY_DOWN:
    case 's':
    case 'S':
        return Move::Down;
    case platform::KEY_LEFT:
    case 'a':
    case 'A':
        return Move::Left;
    case platform::KEY_RIGHT:
    case 'd':
    case 'D':
        return Move::Right;
    default:
        return Move::None;
    }
}

static void end_game() {
    scores_insert(scores, &score_count, MAX_SCORES, score);
    if (!scores_save(scores, score_count, path)) {
        std::cerr << "Failed to save" << std::endl;
    }
}

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    scores_load(scores, MAX_SCORES, &score_count, path);
    start_game();
    platform::RawMode raw; // keyboard set up here, restored on return
    platform::show_cursor(false);
    platform::clear_screen();

    bool running = true;
    while (running) {
        platform::cursor_home();
        print_board();
        if (won) {
            std::cout << "\nYou won!! Keep going";
        } else {
            std::cout << "\n                                                       ";
        }
        if (lost) {
            std::cout << "\nYou are out of moves. U undo, R restart, Q quit";
        } else {
            std::cout << "\n                                                       ";
        }
        if (!platform::key_pressed()) {
            platform::sleep_ms(16);
            continue;
        }

        const int key = platform::read_key();
        const Move m = key_to_move(key);
        if (m != Move::None && !lost) {
            // 移动的函数
            int gained = 0;
            int snapshot[CELL_COUNT + 1];
            board_copy(board, snapshot, CELL_COUNT);
            snapshot[CELL_COUNT] = score;
            if (move_board(board, CELL_COUNT, m, &gained)) {
                history_push(&entries, &hist_count, &hist_capacity, snapshot, CELL_COUNT + 1);
                score += gained;
                spawn_tile(board, CELL_COUNT);
            }
            if (has_won(board, CELL_COUNT)) {
                won = true;
            }
            if (!has_moves(board, CELL_COUNT)) {
                lost = true;
            }
        } else if (key == 'u' || key == 'U') {
            // 悔棋的函数
            int snapshot_out[CELL_COUNT + 1];
            if (history_pop(entries, &hist_count, snapshot_out, CELL_COUNT + 1)) {
                board_copy(snapshot_out, board, CELL_COUNT);
                score = snapshot_out[CELL_COUNT];
                lost = false;
            }
        } else if (key == 'r' || key == 'R') {
            // 成绩计入榜单并重新开始游戏
            end_game();
            start_game();
        } else if (key == 'q' || key == 'Q' || key == platform::KEY_ESC) {
            // 成绩计入榜单并退出
            end_game();
            history_free(&entries, &hist_count, &hist_capacity);
            running = false;
        }
    }

    platform::show_cursor(true);
    platform::clear_screen();
    std::cout << "Final score: " << score << " \n";
    std::cout << "High-score table: " << " \n";
    for (int i = 0; i < score_count; i++) {
        std::cout << i + 1 << ' ' << scores[i] << std::endl;
    }
}
