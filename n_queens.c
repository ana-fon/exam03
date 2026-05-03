#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

int safe(int *board, int row, int col)
{
    for (int i = 0; i < col; i++){
        int diff = board[i] - row;
        if (board[i] == row || diff == col - i || diff == i - col)
            return 0;
    }
    return 1;
}

void    solve(int *board, int n, int col)
{
    if (col == n){
        for(int i = 0; i < n; i++)
            printf("%d%c", board[i], i == n - 1 ? '\n' : ' ');
        return;
    }
    for (int row = 0; row < n; row++){
        if (safe(board, row, col)){
            board[col] = row;
            solve(board, n, col + 1);
        }
    }

}

int main(int ac, char **av)
{
    if (ac != 2) return 1;
    int n = atoi(av[1]);
    if (n < 0) return 1;
    int *board = malloc(n * sizeof(n));
    if (!board) return 1;
    solve(board, n, 0);
    free(board);
    return 0;
}