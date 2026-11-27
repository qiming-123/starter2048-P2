#ifndef COURSES_HISTORY_H
#define COURSES_HISTORY_H


void history_push(int **entries,int *count,int *capacity,const int snapshot[],int width);
bool history_pop(const int *entries,int *count,int snapshot_out[],int width);
void history_free(int **entries,int *count,int *capacity);

#endif