#ifndef COURSES_BOARD_H
#define COURSES_BOARD_H



const int BOARD_SIZE = 4;
const int CELL_COUNT = BOARD_SIZE * BOARD_SIZE;
const int WIN_TILE = 2048;
enum class Move { None, Up, Down, Left, Right};

void clear_board(int board[],int count);
int count_empty(const int board[],int count);
bool spawn_tile(int board[],int count);
bool slide_line(int *first,int step,int count,int *gained);
bool move_board(int board[],int count,Move m,int *gained);
bool has_won(const int board[],int count);
bool has_moves(const int board[],int count);

#endif