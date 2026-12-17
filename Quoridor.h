#ifndef QUORIDOR_H
#define QUORIDOR_H

#include <stdio.h>
#include <stdbool.h>

extern char Board[9][9];

typedef struct {
    int row;
    int col;
} Player;



typedef struct {
    int row;
    int col;
    char direction;
} Wall;


extern int Hwall[9][9];
extern int Vwall[9][9];

extern int Hstart[8][8];
extern int Vstart[8][8];

extern bool A;

extern int turn;
extern int walls_remaining[2];
extern int a;
extern char b;


extern Wall wall;
extern Player player1;
extern Player player2;
extern int is_wall;

void print_board(void);
int Validation(void);
int Winner(void);

int Input(void);
int Update(void);

void InputExecution(void);

#endif
