#include "scores.h"
#include <climits>
#include <cstdio>
#include <cstdlib>
bool scores_insert(int scores[], int *count, int capacity, int score) {
    if (score <= 0) {
        return false;
    }

    int index = 0;
    while (index < (*count) && scores[index] >= score) {
        index++;
    }
    if (index >= capacity) {
        return false;
    }

    int last = ((*count) < capacity) ? *count : capacity - 1;
    for (int i = last; i > index; i--) {
        scores[i] = scores[i - 1];
    }
    scores[index] = score;
    if (*count < capacity) {
        (*count)++;
    }
    return true;
}

bool scores_load(int scores[], int capacity, int *count, const char *path) {
    *count = 0;
    std::FILE *f = std::fopen(path, "r");
    if (f == nullptr) {
        return false;
    }
    char line[64];
    while (std::fgets(line, sizeof(line), f) != nullptr) {
        char *end = nullptr;
        long num = std::strtol(line, &end, 10);
        if (end == line) {
            continue; // fail
        }
        if (num > INT_MAX) { // 防止下面的引用score_insert的intscore越界
            continue;        // num小于零的判断写在score_insert
        }
        scores_insert(scores, count, capacity, static_cast<int>(num));
    }
    (void) std::fclose(f);
    return true;
}

bool scores_save(const int scores[], int count, const char *path) {
    std::FILE *f = std::fopen(path, "w");
    if (f == nullptr) {
        return false;
    }
    bool checker = true;
    for (int i = 0; i < count; i++) {
        if (std::fprintf(f, "%d\n", scores[i]) < 0) {
            checker = false;
            break;
        }
    }
    if (std::fclose(f) != 0) {
        checker = false;
    }
    return checker;
}
