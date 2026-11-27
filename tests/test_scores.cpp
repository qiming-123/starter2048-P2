#include "tiny_test.h"

#include "scores.h"

TEST(insert_keeps_the_table_sorted) {
    int scores[MAX_SCORES] = {500, 320, 100};
    int count = 3;

    CHECK(scores_insert(scores, &count, MAX_SCORES, 380));
    CHECK_EQ(count, 4);
    CHECK_EQ(scores[0], 500);
    CHECK_EQ(scores[1], 380); // 插在中间，不是末尾
    CHECK_EQ(scores[2], 320);
    CHECK_EQ(scores[3], 100);
}

TEST(insert_into_a_full_table_drops_the_lowest) {
    int scores[MAX_SCORES] = {600, 500, 320, 100, 50};
    int count = 5;

    CHECK(scores_insert(scores, &count, MAX_SCORES, 80));
    CHECK_EQ(count, 5); // 满表条数不变
    CHECK_EQ(scores[3], 100);
    CHECK_EQ(scores[4], 80); // 50 被淘汰
}

TEST(insert_rejects_zero_and_negative_scores) {
    int scores[MAX_SCORES] = {500};
    int count = 1;

    CHECK(!scores_insert(scores, &count, MAX_SCORES, 0));
    CHECK(!scores_insert(scores, &count, MAX_SCORES, -42));
    CHECK_EQ(count, 1);       // 条数没变
    CHECK_EQ(scores[0], 500); // 内容没动
}

TEST(insert_rejects_a_score_that_does_not_beat_a_full_table) {
    int scores[MAX_SCORES] = {600, 500, 320, 100, 50};
    int count = 5;

    CHECK(!scores_insert(scores, &count, MAX_SCORES, 30));
    CHECK(!scores_insert(scores, &count, MAX_SCORES, 50)); // 打平最后一名也不算赢
    CHECK_EQ(count, 5);
    CHECK_EQ(scores[4], 50); // 原样保留
}

TEST(insert_keeps_equal_scores_when_there_is_room) {
    int scores[MAX_SCORES] = {500, 320, 100};
    int count = 3;

    CHECK(scores_insert(scores, &count, MAX_SCORES, 320));
    CHECK_EQ(count, 4);
    CHECK_EQ(scores[1], 320); // 两个 320 并列保留
    CHECK_EQ(scores[2], 320);
    CHECK_EQ(scores[3], 100);
}

TEST(load_of_a_missing_file_returns_false_and_an_empty_table) {
    int scores[MAX_SCORES];
    int count = 99;

    CHECK(!scores_load(scores, MAX_SCORES, &count, "no_such_file_anywhere.txt"));
    CHECK_EQ(count, 0); // 打不开也要把 count 清零
}

TEST(save_then_load_round_trips_the_table) {
    const char *path = "test_round_trip.txt";
    int out[MAX_SCORES] = {500, 320, 100};
    const int out_count = 3;

    CHECK(scores_save(out, out_count, path));

    int in[MAX_SCORES];
    int in_count = 0;
    CHECK(scores_load(in, MAX_SCORES, &in_count, path));
    CHECK_EQ(in_count, out_count);
    for (int i = 0; i < out_count; ++i) {
        CHECK_EQ(in[i], out[i]);
    }
    std::remove(path); // 清理临时文件
}

TEST(save_replaces_the_old_contents) {
    const char *path = "test_replace.txt";
    int first[MAX_SCORES] = {900, 800, 700, 600, 500};
    int second[MAX_SCORES] = {42};

    CHECK(scores_save(first, 5, path));
    CHECK(scores_save(second, 1, path)); // 短表覆盖长表

    int in[MAX_SCORES];
    int in_count = 0;
    CHECK(scores_load(in, MAX_SCORES, &in_count, path));
    CHECK_EQ(in_count, 1); // 旧的五条必须消失
    CHECK_EQ(in[0], 42);
    std::remove(path);
}

TEST(load_survives_a_corrupted_file) {
    const char *path = "test_corrupt.txt";
    std::FILE *f = std::fopen(path, "w"); // 亲手造一个脏文件
    fprintf(f, "300\n");
    fprintf(f, "hello world\n");          // 乱码行
    fprintf(f, "-50\n");                  // 负数
    fprintf(f, "99999999999999999999\n"); // int 装不下
    fprintf(f, "100\n");
    fprintf(f, "200\n"); // 乱序
    fprintf(f, "400\n");
    fprintf(f, "500\n");
    fprintf(f, "600\n"); // 超过 5 条
    std::fclose(f);

    int scores[MAX_SCORES];
    int count = 0;
    CHECK(scores_load(scores, MAX_SCORES, &count, path));
    CHECK_EQ(count, MAX_SCORES); // 恰好 5 条，不多
    for (int i = 1; i < count; ++i) {
        CHECK(scores[i - 1] >= scores[i]); // 降序
        CHECK(scores[i] > 0);              // 无非法值
    }
    CHECK_EQ(scores[0], 600); // 最大确实登顶
    std::remove(path);
}

TEST(save_to_an_unwritable_place_returns_false) {
    int scores[MAX_SCORES] = {100};
    CHECK(!scores_save(scores, 1, "no_such_dir_xyz/scores.txt"));
    // 不崩溃、不抛异常，只是礼貌地返回 false
}

int main() {
    return tiny_test::run_all();
}
