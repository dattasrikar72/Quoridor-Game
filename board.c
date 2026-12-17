#include "Quoridor.h"

char Board[9][9];
int Hstart[8][8] = {0};
int Hwall[9][9] = {0};
int Vwall[9][9] = {0};


int Vstart[8][8] = {0};

Player player1 = {8, 4};
Wall wall = {0, 0, '\0'};
bool A = true;


Player player2 = {0, 4};
int is_wall = 0;

int a;
char b;

int turn = 0;
int walls_remaining[2] = {10, 10};



void print_board(void){

    printf("\n");

    for (int i = 0; i < 9; i++){

        printf("  .");

        for (int j = 0; j < 9; j++){


            if (i > 0 && Hwall[i-1][j]){
    
                printf("---.");

            }
            else{

                printf("   .");
            }
        }

        printf("\n%d  ", i+1);

        for (int j = 0; j < 9; j++){
            printf(" %c ", Board[i][j]);

            if (j < 8 && Vwall[i][j]){

                printf("|");
            }
            else{

                printf(" ");
            }
        
        }

        printf("\n");
    }

    printf("  .   .   .   .   .   .   .   .   .   .\n");

    printf("   ");

    for (char i = 'A'; i <= 'I'; i++){

        printf(" %c  ", i);
    }

    printf("\n");
}
