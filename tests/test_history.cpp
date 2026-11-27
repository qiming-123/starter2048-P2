#include "tiny_test.h"

#include "history.h"
#include "board.h"                              // 为了 CELL_COUNT：棋盘+分数的宽度

TEST(pop_on_an_empty_history_refuses_and_touches_nothing) {
    int *entries = nullptr;
    int count = 0;
    int capacity = 0;
    int out[4] = {9, 9, 9, 9};

    CHECK(!history_pop(entries, &count, out, 4));   // 空栈必须拒绝
    CHECK_EQ(count, 0);
    for (int i = 0; i < 4; ++i) {
        CHECK_EQ(out[i], 9);                        // 而且 snapshot_out 一个字节都不许动
    }
    history_free(&entries, &count, &capacity);      // 对空历史 free 也必须安全
}

TEST(push_grows_capacity_when_full) {
    int *entries = nullptr;
    int count = 0;
    int capacity = 0;
    int snap[2] = {1, 2};

    for (int i = 0; i < 5; ++i) {               // 初始容量 4，第 5 次 push 必然触发翻倍
        history_push(&entries, &count, &capacity, snap, 2);
    }

    CHECK_EQ(count, 5);
    CHECK_EQ(capacity, 8);                      // 4 翻倍一次是 8
    history_free(&entries, &count, &capacity);
}

TEST(snapshots_survive_growth_and_come_out_last_in_first_out) {
    int *entries = nullptr;
    int count = 0;
    int capacity = 0;

    for (int s = 0; s < 10; ++s) {              // 10 份快照，至少扩容两次
        int snap[3] = {s, s * 10, s * 100};
        history_push(&entries, &count, &capacity, snap, 3);
    }
    CHECK_EQ(count, 10);

    for (int s = 9; s >= 0; --s) {              // 后进先出：先弹出 9，最后弹出 0
        int out[3] = {0, 0, 0};
        CHECK(history_pop(entries, &count, out, 3));
        CHECK_EQ(out[0], s);
        CHECK_EQ(out[1], s * 10);
        CHECK_EQ(out[2], s * 100);
    }
    CHECK_EQ(count, 0);
    history_free(&entries, &count, &capacity);
}

TEST(push_stores_a_copy_not_a_view) {
    int *entries = nullptr;
    int count = 0;
    int capacity = 0;
    int snap[3] = {1, 2, 3};

    history_push(&entries, &count, &capacity, snap, 3);
    snap[0] = 99;                               // 篡改原数组……

    int out[3] = {0, 0, 0};
    CHECK(history_pop(entries, &count, out, 3));
    CHECK_EQ(out[0], 1);                        // ……已存的快照必须还是当时的样子
    history_free(&entries, &count, &capacity);
}

TEST(a_full_board_and_score_survive_a_round_trip) {
    int *entries = nullptr;
    int count = 0;
    int capacity = 0;
    const int width = CELL_COUNT + 1;           // 游戏里快照的真实宽度：16 格 + 分数
    int snap[17];
    for (int i = 0; i < CELL_COUNT; ++i) {
        snap[i] = i * 2;                        // 假装是棋盘
    }
    snap[CELL_COUNT] = 1234;                    // 分数

    history_push(&entries, &count, &capacity, snap, width);

    int out[17];
    for (int i = 0; i < width; ++i) {
        out[i] = 0;
    }
    CHECK(history_pop(entries, &count, out, width));
    for (int i = 0; i < width; ++i) {
        CHECK_EQ(out[i], snap[i]);
    }
    history_free(&entries, &count, &capacity);
}

TEST(history_free_resets_everything_and_is_safe_to_call_twice) {
    int *entries = nullptr;
    int count = 0;
    int capacity = 0;
    int snap[2] = {5, 6};
    history_push(&entries, &count, &capacity, snap, 2);

    history_free(&entries, &count, &capacity);
    CHECK(entries == nullptr);
    CHECK_EQ(count, 0);
    CHECK_EQ(capacity, 0);

    history_free(&entries, &count, &capacity);  // 规格书要求：第二次调用无害
    CHECK(entries == nullptr);
}

int main() {
    return tiny_test::run_all();
}