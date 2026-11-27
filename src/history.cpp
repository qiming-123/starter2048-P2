#include "history.h"
#include <cassert>
void history_push(int **entries,int *count,int *capacity,const int snapshot[],int width){
    assert(entries != nullptr);
    assert(count != nullptr);
    assert(capacity != nullptr);
    assert(snapshot != nullptr);
    //若内存不够翻倍堆区空间
    if (*count == *capacity) {
        int new_capacity = (*capacity == 0) ? 4 : (*capacity)*2;
        int *next = new int[new_capacity * width];
        for(int i = 0; i < (*capacity * width); i++){
            next[i] = (*entries)[i];
        }
        delete[] (*entries);
        *capacity = new_capacity;
        *entries = next;
    }
    for(int i = 0; i < width; i++){
        (*entries)[i+(*count)*width] = snapshot[i];
    }
    (*count)++;
}

bool history_pop(const int *entries,int *count,int snapshot_out[],int width){
    assert(count != nullptr);
    assert(snapshot_out != nullptr);
    if (*count == 0){
        return false;
    }
    assert(entries != nullptr);
    (*count)--;
    for (int i = 0; i < width; i++){
        snapshot_out[i] = entries[(*count)*width+i];
    }
    return true;
}

void history_free(int **entries,int *count,int *capacity){
    assert(entries != nullptr);
    assert(count != nullptr);
    assert(capacity != nullptr);
    delete[] *entries;
    *entries = nullptr;
    *count = 0;
    *capacity = 0;
}