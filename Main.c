#include "Quoridor.h"
#include <string.h>

int CheckMove( int current_row,int current_col,  int target_row, int target_col ){
    int wall_row;
    int wall_col;


    if (target_row<0 || target_row >=9 || target_col < 0 ||target_col>=9){
        return 0;
    }

    if (target_row ==current_row + 1   || target_row ==current_row - 1){
        if (target_col == current_col){
            wall_row = current_row;

            if (target_row < current_row){
                wall_row = target_row;
            }
            if (Hwall[wall_row][current_col]){
                return 0;
            }
            return 1;
        }
    }

    if (target_row== current_row){
        if (target_col== current_col + 1 || target_col== current_col - 1){
            wall_col=current_col;

            if (target_col< current_col){
                wall_col = target_col;
            }
            if (Vwall[current_row][wall_col]){
                return 0;
            }

            return 1;
        }
    }

    return 0;
}

int Winner(void){

    if (player1.row ==0){
        return 1;
    }

    if (player2.row== 8){
        return 2;
    }

    return 0;
}

int recurs(int nowrow,int nowcol,  int goalrow,int visited[9][9]){
    if (nowrow<0 || nowrow>=9 || nowcol< 0 || nowcol>= 9){
        return 0;
    }

    if (visited [ nowrow][nowcol]){
        return 0;
    }

    if (nowrow ==  goalrow){
        return 1;
    }

    visited[nowrow][nowcol ] = 1;

    // up
    if (nowrow > 0 && !Hwall[nowrow - 1 ][nowcol]){
        if (recurs(nowrow - 1, nowcol,goalrow, visited)){
            return 1;
        }
    }
    // down
    if (nowrow < 8 && !Hwall[nowrow][nowcol]){
        if (recurs(nowrow + 1, nowcol, goalrow, visited)){
            return 1;
        }
    }

    // left
    if (nowcol > 0 && !Vwall[nowrow][nowcol - 1]){
        if (recurs(nowrow, nowcol - 1, goalrow, visited)){
            return 1;
        }
    }

    // Right
    if (nowcol < 8 && !Vwall[nowrow][nowcol]){
        if (recurs(nowrow, nowcol + 1, goalrow, visited)){
            return 1;
        }
    }

    return 0;
}
int Validation(void){
    int current_row;
    int current_col;

    int opponent_row;

    int  opponent_col;

    int target_row;
    int target_col;

    int row_difference;
    int col_difference;

    int jump_row;
    int jump_col ;

    if ( !A ||Winner() !=0 ){
        return 0;
    }

    if (is_wall) {
        target_row = wall.row;
        target_col = wall.col;
    }
    else {
        if (a < 1 || a > 9 || b < 'A' || b > 'I'){
            return 0;
        }
        target_row = a - 1;
        target_col = b - 'A';
    }

    if (is_wall){
        if ( walls_remaining[ turn]==0){
            return 0;
        }
        if (target_row < 0 || target_row >= 8 || target_col < 0 || target_col >= 8){
            return 0;
        }
        if (wall.direction != 'h' && wall.direction != 'v'){
            return 0;
        }

        if (wall.direction  == 'h'){
            if (Hwall[target_row][target_col] || Hwall[target_row][target_col+1] || Vstart[target_row][target_col]){
                return 0;
            }

            Hwall[target_row][target_col] = 1;
            Hwall[target_row][target_col+1] = 1;
        }
        else{
            if (Vwall[target_row][target_col] ||Vwall[target_row+1][target_col] || Hstart[target_row][target_col]){
                return 0;
            }

            Vwall[target_row][target_col] = 1;
            Vwall[target_row+1][target_col] = 1;
        }

        int visited1[9][9] = {0};
        int visited2[9][9] = {0};

        int path1=recurs( player1.row, player1.col, 0, visited1);
        int path2=  recurs(player2.row, player2.col,8  , visited2);

        if (wall.direction == 'h'){
            Hwall[target_row][ target_col] = 0;
            Hwall[ target_row][target_col+1] = 0;
        }
        else{
            Vwall[target_row][target_col] = 0;
            Vwall[target_row+1][target_col] = 0;
        }

        return path1 && path2;
    }

    if (target_row < 0  || target_row>=9|| target_col <0||target_col>= 9){
        return 0;
    }

    if (turn ==0){
        current_row = player1.row;
        current_col = player1.col;

        opponent_row = player2.row ;
        opponent_col =player2.col;
    }
    else{
        current_row=player2.row;
        current_col=player2.col;

        opponent_row =player1.row;
        opponent_col= player1.col;
    }

    if ( Board[ target_row][ target_col] != ' '){
        return 0;
    }

    if (target_row ==current_row + 1   || target_row ==current_row - 1){
        if (target_col == current_col){
            int wall_row = current_row;

            if (target_row < current_row){
                wall_row = target_row;
            }
            if (Hwall[wall_row][current_col]){
                return 0;
            }
            return 1;
        }
    }

    if (target_row== current_row){
        if (target_col== current_col + 1 || target_col== current_col - 1){
            int wall_col=current_col;

            if (target_col< current_col){
                wall_col = target_col;
            }
            if (Vwall[current_row][wall_col]){
                return 0;
            }

            return 1;
        }
    }

    if ( !CheckMove(current_row,current_col, opponent_row,  opponent_col)){
        return 0;
    }

    row_difference = opponent_row-current_row;
    col_difference=opponent_col - current_col;

    jump_row = opponent_row+row_difference;

    jump_col= opponent_col + col_difference ;


    if (CheckMove( opponent_row,opponent_col, jump_row, jump_col )){
        return target_row==jump_row && target_col == jump_col;
    }

    if (!CheckMove(opponent_row, opponent_col,target_row, target_col)){
        return 0;
    }
    if ( row_difference !=0){
        return target_row == opponent_row;
    }
    return target_col == opponent_col;
}

int Input(void){
    printf("Enter move (e.g. E5) or wall (e.g. E4h): ");

    char input[100];

    is_wall = 0;
    char trailing_char;
    wall.row = 0;
    wall.col = 0;
    wall.direction = '\0';
    char direction;

    char row;
    int next;

    if (fgets(input, 100, stdin)== NULL){
        return -1;
    }

    if (strchr( input, '\n')==NULL){
        next =getchar() ;
        if (next != EOF){
            while (next != '\n' && next != EOF){
                next = getchar();
            }
            return 0;
        }
    }

    int scanned = sscanf( input,  " %c %c %c %c", &b,&row, &direction, &trailing_char );

    if (scanned < 2 || scanned > 3){
        return 0;
    }
    if (row<'1' || row >'9' ){
        return 0;
    }
    a = row - '0';

    if (b >= 'a' && b <='z'){
        b = b - 'a' + 'A';
    }

    if (scanned== 3){
        if (direction=='H' ||direction== 'V'){
            direction = direction - 'A' + 'a';
        }
        if (direction != 'h' && direction != 'v'){
            return 0;
        }
        if (a < 1 || a > 8 || b < 'A' || b > 'H'){
            return 0;
        }
        wall.row = a - 1;
        wall.col = b - 'A';
        wall.direction = direction;
        is_wall = 1;
    }

    return Validation();
}

int Update(void){
    int target_row;
    int target_col;

    if (!Validation()){
        return 0;
    }

    if (is_wall) {
        target_row = wall.row;
        target_col = wall.col;
    }
    else {

        target_row = a - 1;

        target_col = b - 'A';
    }

    if (is_wall){
        if (wall.direction == 'h'){
            Hwall[target_row][ target_col] = 1;

            Hwall[target_row][target_col+1]=1;
            Hstart[target_row][target_col] = 1;
        }
        else{
            Vwall[target_row][target_col] = 1;

            Vwall[target_row+1][target_col]=1;
            Vstart[target_row][target_col] = 1;
        }

        walls_remaining[ turn ]--;

        printf("Wall placed successfully at %c%d (%c)\n", 'A' + wall.col, wall.row + 1, wall.direction);
        return 1;
    }

    if (turn == 0){
        Board[target_row][target_col] = Board[player1.row][player1.col];
        Board[player1.row][player1.col] = ' ';

        player1.col = target_col;
        
        player1.row = target_row;
    }
    else{
        Board[target_row][target_col] = Board[player2.row][player2.col];        
        Board[player2.row][player2.col] = ' ';

        player2.col = target_col;

        player2.row = target_row;
    }

    return 1;
}

void InputExecution(void){
    int result = Input();

    while (result == 0){

        printf("Sorry! That's not a valid move or wall placement\n");

        result = Input();


    }


    if (result == -1){
        A = false;
        return;
    }

    Update();

}

int main(void){
    int winner;

    for (int i = 0; i < 9; i++){
        for (int j = 0; j < 9; j++){
            Board[i][j] = ' ';
        }
    }

    Board[0][4] = '2';
    Board[8][4] = '1';

    player1.row = 8;
    player1.col = 4;

    player2.row = 0;
    player2.col = 4;

    print_board();

    while(A){
        if (turn){
            printf( "Player 2's turn (%d walls remaining)\n",walls_remaining[1] );

        }
        else{

            printf(  "Player 1's turn (%d walls remaining)\n", walls_remaining[0]);
        }
        InputExecution();

        if (!A){
            break;
        }

        print_board() ;

        winner= Winner() ;

        if (winner!=0){
            printf( "Player %d wins!\n",winner );

            A = false;
            break;
        }

        if (turn == 1){
            turn = 0;
        }

        else{
            turn = 1;
        }
    }
    return 0;
}
