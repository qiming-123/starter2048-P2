#include "tiny_test.h"

#include "board.h"

TEST(clear_board_fills_every_cell_with_zero) {
    int board[CELL_COUNT];
    for (int i = 0; i < CELL_COUNT; ++i) {
        board[i] = i + 1;                       // 先填满非零值，证明清零确实发生了
    }

    clear_board(board, CELL_COUNT);

    for (int i = 0; i < CELL_COUNT; ++i) {
        CHECK_EQ(board[i], 0);
    }
}

TEST(count_empty_counts_only_the_zero_cells) {
    int board[CELL_COUNT];
    clear_board(board, CELL_COUNT);
    CHECK_EQ(count_empty(board, CELL_COUNT), CELL_COUNT);

    board[0] = 2;                               // 占掉两个格子，空位应该少两个
    board[15] = 4;
    CHECK_EQ(count_empty(board, CELL_COUNT), CELL_COUNT - 2);
}

TEST(spawn_tile_fills_the_only_empty_cell_with_a_two) {
    int board[CELL_COUNT];
    for (int i = 0; i < CELL_COUNT; ++i) {
        board[i] = 2;
    }
    board[7] = 0;                               // 只剩一个空格，随机性被"逼死"

    CHECK(spawn_tile(board, CELL_COUNT));
    CHECK_EQ(board[7], 2);
    CHECK_EQ(count_empty(board, CELL_COUNT), 0);
}

TEST(spawn_tile_on_a_full_board_refuses_and_changes_nothing) {
    int board[CELL_COUNT];
    for (int i = 0; i < CELL_COUNT; ++i) {
        board[i] = 4;
    }

    CHECK(!spawn_tile(board, CELL_COUNT));
    for (int i = 0; i < CELL_COUNT; ++i) {
        CHECK_EQ(board[i], 4);
    }
}

TEST(slide_line_merges_each_pair_at_most_once) {
    int line[4] = {2, 2, 2, 2};
    int gained = 0;
    CHECK(slide_line(line, 1, 4, &gained));
    CHECK_EQ(line[0], 4);
    CHECK_EQ(line[1], 4);
    CHECK_EQ(line[2], 0);
    CHECK_EQ(line[3], 0);
    CHECK_EQ(gained, 8);
}

TEST(slide_line_two_two_four_becomes_four_four) {
    int line[4] = {2, 2, 4, 0};
    int gained = 0;
    CHECK(slide_line(line, 1, 4, &gained));
    CHECK_EQ(line[0], 4);
    CHECK_EQ(line[1], 4);
    CHECK_EQ(line[2], 0);
    CHECK_EQ(line[3], 0);
    CHECK_EQ(gained, 4);
}

TEST(slide_line_with_negative_step_slides_the_other_way) {
    int line[4] = {2, 0, 2, 4};
    int gained = 0;
    CHECK(slide_line(&line[3], -1, 4, &gained));
    CHECK_EQ(line[0], 0);
    CHECK_EQ(line[1], 0);
    CHECK_EQ(line[2], 4);
    CHECK_EQ(line[3], 4);
    CHECK_EQ(gained, 4);
}

TEST(slide_line_works_down_a_column) {
    int board[CELL_COUNT];
    clear_board(board, CELL_COUNT);
    board[0] = 2;
    board[4] = 2;
    int gained = 0;
    CHECK(slide_line(&board[0], 4, 4, &gained));
    CHECK_EQ(board[0], 4);
    CHECK_EQ(board[4], 0);
    CHECK_EQ(gained, 4);
}

TEST(slide_line_returns_false_and_accepts_null_gained_when_nothing_changes) {
    int line[4] = {2, 4, 8, 16};
    CHECK(!slide_line(line, 1, 4, nullptr));
    CHECK_EQ(line[0], 2);
    CHECK_EQ(line[1], 4);
    CHECK_EQ(line[2], 8);
    CHECK_EQ(line[3], 16);
}

TEST(move_board_slides_the_whole_board_left) {
    int board[CELL_COUNT] = {
        2, 0, 0, 2,
        0, 4, 4, 0,
        0, 0, 0, 0,
        8, 0, 8, 0
    };
    int gained = 0;
    CHECK(move_board(board, CELL_COUNT, Move::Left, &gained));

    const int expected[CELL_COUNT] = {
        4, 0, 0, 0,     // 2+2 合并
        8, 0, 0, 0,     // 4+4 合并
        0, 0, 0, 0,     // 空行不动
        16, 0, 0, 0     // 8+8 合并
    };
    for (int i = 0; i < CELL_COUNT; ++i) {
        CHECK_EQ(board[i], expected[i]);
    }
    CHECK_EQ(gained, 4 + 8 + 16);       // 三条线的得分累加进同一个 gained
}

TEST(move_board_slides_the_whole_board_right) {
    int board[CELL_COUNT] = {
        2, 0, 0, 2,
        0, 4, 4, 0,
        0, 0, 0, 0,
        8, 0, 8, 0
    };
    int gained = 0;
    CHECK(move_board(board, CELL_COUNT, Move::Right, &gained));

    const int expected[CELL_COUNT] = {
        0, 0, 0, 4,
        0, 0, 0, 8,
        0, 0, 0, 0,
        0, 0, 0, 16
    };
    for (int i = 0; i < CELL_COUNT; ++i) {
        CHECK_EQ(board[i], expected[i]);
    }
    CHECK_EQ(gained, 4 + 8 + 16);
}

TEST(move_board_slides_the_whole_board_up) {
    int board[CELL_COUNT] = {
        0, 2, 0, 0,
        0, 0, 0, 0,
        0, 0, 4, 0,
        0, 2, 0, 0
    };
    int gained = 0;
    CHECK(move_board(board, CELL_COUNT, Move::Up, &gained));

    const int expected[CELL_COUNT] = {
        0, 4, 4, 0,     // 第 1 列两个 2 合并；第 2 列的 4 只是上移，不合并
        0, 0, 0, 0,
        0, 0, 0, 0,
        0, 0, 0, 0
    };
    for (int i = 0; i < CELL_COUNT; ++i) {
        CHECK_EQ(board[i], expected[i]);
    }
    CHECK_EQ(gained, 4);
}

TEST(move_board_slides_the_whole_board_down) {
    int board[CELL_COUNT] = {
        0, 2, 0, 0,
        0, 0, 0, 0,
        0, 0, 4, 0,
        0, 2, 0, 0
    };
    int gained = 0;
    CHECK(move_board(board, CELL_COUNT, Move::Down, &gained));

    const int expected[CELL_COUNT] = {
        0, 0, 0, 0,
        0, 0, 0, 0,
        0, 0, 0, 0,
        0, 4, 4, 0      // 同样的初始棋盘，方向不同，结果贴底
    };
    for (int i = 0; i < CELL_COUNT; ++i) {
        CHECK_EQ(board[i], expected[i]);
    }
    CHECK_EQ(gained, 4);
}

TEST(move_board_none_changes_nothing_and_returns_false) {
    int board[CELL_COUNT] = {
        2, 0, 0, 2,
        0, 4, 4, 0,
        0, 0, 0, 0,
        8, 0, 8, 0
    };
    const int before[CELL_COUNT] = {
        2, 0, 0, 2,
        0, 4, 4, 0,
        0, 0, 0, 0,
        8, 0, 8, 0
    };
    CHECK(!move_board(board, CELL_COUNT, Move::None, nullptr));
    for (int i = 0; i < CELL_COUNT; ++i) {
        CHECK_EQ(board[i], before[i]);  // 一个格子都不许动
    }
}

TEST(has_won_detects_a_win_tile) {
    int board[CELL_COUNT];
    clear_board(board, CELL_COUNT);
    board[9] = WIN_TILE;
    CHECK(has_won(board, CELL_COUNT));
}

TEST(has_won_is_false_without_a_win_tile) {
    int board[CELL_COUNT];
    clear_board(board, CELL_COUNT);
    board[0] = 1024;                        // 最接近边界的"还没赢"
    board[15] = 1024;
    CHECK(!has_won(board, CELL_COUNT));
}

TEST(has_moves_is_true_when_there_is_an_empty_cell) {
    int board[CELL_COUNT] = {
        2, 4, 2, 4,
        4, 2, 4, 2,
        2, 4, 2, 4,
        4, 2, 4, 0          // 只有一个空格，满盘无任何可合并
    };
    CHECK(has_moves(board, CELL_COUNT));
}

TEST(has_moves_is_true_when_a_merge_is_available) {
    int board[CELL_COUNT] = {
        2, 4, 2, 4,
        4, 2, 4, 2,
        2, 4, 8, 8,         // 一对相邻的 8：满盘但还能救
        4, 2, 4, 2
    };
    CHECK(has_moves(board, CELL_COUNT));
}

TEST(has_moves_ignores_equal_tiles_across_a_row_edge) {
    int board[CELL_COUNT] = {
        2, 4, 2, 4,
        4, 2, 4, 2,
        2, 4, 2, 4,
        4, 2, 4, 2          // 满盘、棋盘图案交错：没有任何相邻相等
    };
    CHECK(!has_moves(board, CELL_COUNT));
}

int main() {
    return tiny_test::run_all();
}