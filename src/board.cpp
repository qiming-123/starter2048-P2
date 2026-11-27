#include "board.h"
#include <cassert>
#include <cstdlib>

void clear_board(int board[], int count) {
    for (int i = 0; i < count; i++) {
        board[i] = 0;
    }
}

int count_empty(const int board[], int count) {
    int empty = 0;
    for (int i = 0; i < count; i++) {
        if (board[i] == 0) {
            empty++;
        }
    }
    return empty;
}

bool spawn_tile(int board[], int count) {
    const int empty = count_empty(board, count);
    if (empty == 0) {
        return false;
    }
    int target = std::rand() % empty;
    for (int i = 0; i < count; i++) {
        if (board[i] == 0) {
            if (target == 0) {
                board[i] = 2;
                return true;
            }
            target--;
        }
    }
    return false;
}

bool slide_line(int *first, int step, int count, int *gained) {
    bool changed = false;
    int w = 0;
    for (int k = 0; k < count; k++) {
        if (first[k * step] != 0) {
            if (w != k) {
                first[w * step] = first[k * step];
                changed = true; // 有方块换了位置
            }
            w++;
        }
    } // 把所有非零的值移到前面，然后清除尾巴
    for (int k = w; k < count; ++k) { // 尾巴清零
        first[k * step] = 0;
    } // 移动
    for (int i = 0; i < count - 1; i++) {
        if (first[i * step] != 0 && first[i * step] == first[(i + 1) * step]) {
            first[i * step] *= 2;
            if (gained != nullptr) {
                *gained += first[i * step]; // 加上的是“新方块的值”
            }
            first[(i + 1) * step] = 0; // 被合并的方块消失
            i++;                       // 跳过下一格：每块每次最多合并一次
            changed = true;
        }
    } // 合并
    w = 0;
    for (int k = 0; k < count; k++) {
        if (first[k * step] != 0) {
            if (w != k) {
                first[w * step] = first[k * step];
                changed = true; // 有方块换了位置
            }
            w++;
        }
    }
    for (int k = w; k < count; ++k) { // 尾巴清零
        first[k * step] = 0;
    } // 再次移动
    return changed;
}

bool move_board(int board[], int count, Move m, int *gained) {
    assert(count == CELL_COUNT);
    bool changed = false;
    switch (m) {
    case Move::None:
        break;
    case Move::Left:
        for (int line = 0; line < BOARD_SIZE; line++) {
            if (slide_line(&board[line * BOARD_SIZE], 1, BOARD_SIZE, gained)) {
                changed = true;
            }
        }
        break;
    case Move::Right:
        for (int line = 0; line < BOARD_SIZE; line++) {
            if (slide_line(&board[line * BOARD_SIZE + BOARD_SIZE - 1], -1, BOARD_SIZE, gained)) {
                changed = true;
            }
        }
        break;
    case Move::Up:
        for (int col = 0; col < BOARD_SIZE; col++) {
            if (slide_line(&board[col], BOARD_SIZE, BOARD_SIZE, gained)) {
                changed = true;
            }
        }
        break;
    case Move::Down:
        for (int col = 0; col < BOARD_SIZE; col++) {
            if (slide_line(&board[col + BOARD_SIZE * (BOARD_SIZE - 1)], -BOARD_SIZE, BOARD_SIZE,
                           gained)) {
                changed = true;
            }
        }
        break;
    default:
        break;
    }
    return changed;
}

bool has_won(const int board[], int count) {
    for (int i = 0; i < count; ++i) {
        if (board[i] >= WIN_TILE) {
            return true;
        }
    }
    return false;
}

bool has_moves(const int board[], int count) {
    // 先检查是否全部满
    if (count_empty(board, count) > 0) {
        return true;
    }
    // 检查邻居
    for (int i = 0; i <= BOARD_SIZE * 3; i += BOARD_SIZE) {
        for (int j = 0; j < BOARD_SIZE - 1; j++) {
            if (board[i + j] == board[i + j + 1]) {
                return true;
            }
        }
    }
    // 检查下方
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j <= BOARD_SIZE * 2; j += BOARD_SIZE) {
            if (board[i + j] == board[i + j + 4]) {
                return true;
            }
        }
    }
    return false;
}
