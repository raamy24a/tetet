#include "stdlib.h"
#include "stdio.h"

int is_safe(int **board, int row, int col, int n)
{
    int i, j;

    i = row;
    j = col - 1;
    while (j >= 0)
    {
        if (board[i][j] == 1)
            return (0);
        j--;
    }
    i = row - 1;
    j = col - 1;

    while (i >= 0 && j >= 0)
    {
        if (board[i][j] == 1)
            return (0);
        i--;
        j--;
    }
    i = row + 1;
    j = col - 1;

    while (i < n && j >= 0)
    {
        if (board[i][j] == 1)
            return (0);
        i++;
        j--;
    }

    return (1);
}
void printfunction(int **board, int n)
{
    int i, j;
    i = 0;
    while (i < n)
    {
        j = 0;
        while (j < n)
        {
            if (board[i][j] == 1)
                printf ("%d ", j + 1);
            j++;
        }
        i++;
    }
    printf ("\n");
}
void n_queens(int n, int row, int **board)
{
    int col;

    if (row == n)
    {
        printfunction(board, n);
        return ;
    }
    col = 0;
    while(col < n)
    {
        if (is_safe(board, col, row, n))
        {
            board[col][row] = 1;
            n_queens(n,row + 1, board);
            board[col][row] = 0;
        }
        col++;
    }
}

int main(int argc, char *argv[])
{
    int n;
    int i;
    int j;
    int **board;

    i = 0;
    if (argc != 2)
        return (1);
    n = atoi(argv[1]);
    board = malloc(sizeof(int *) * n);
    while (i < n)
    {
        board[i] = malloc(sizeof(int) * n);
        i++;
    }
    i = 0;
    while (i < n)
    {
        j = 0;
        while (j < n)
        {
            board[i][j] = 0;
            j++;
        }
        i++;
    }
    n_queens(n, 0, board);
    return (0);
}