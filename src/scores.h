#ifndef COURSES_SCORES_H
#define COURSES_SCORES_H


const int MAX_SCORES = 5;
bool scores_insert(int scores[],int *count,int capacity,int score);
bool scores_load(int scores[],int capacity,int *count,const char *path);
bool scores_save(const int scores[],int count,const char *path);

#endif