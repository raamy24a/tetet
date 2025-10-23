#include "stdlib.h"

#include <stdlib.h>
#include <stdio.h>

int is_safe(int **board, int row, int col, int n)
{
    int i, j;

    // 🔹 Vérifie la colonne au-dessus
    i = 0;
    while (i < row)
    {
        if (board[i][col] == 1)
            return (0);
        i++;
    }

    // 🔹 Vérifie la diagonale gauche haute
    i = row - 1;
    j = col - 1;
    while (i >= 0 && j >= 0)
    {
        if (board[i][j] == 1)
            return (0);
        i--;
        j--;
    }

    // 🔹 Vérifie la diagonale droite haute
    i = row - 1;
    j = col + 1;
    while (i >= 0 && j < n)
    {
        if (board[i][j] == 1)
            return (0);
        i--;
        j++;
    }

    // ✅ Aucun conflit détecté
    return (1);
}


void print_board(int **board, int n)
{
    int i, j;

    i = 0;
    while (i < n)
    {
        j = 0;
        while (j < n)
        {
            if (board[i][j])
                printf ("%d", j + 1);
            j++;
        }
        i++;
    }
    printf("\n");
}

void n_queens(int n, int row, int **board)
{
    int col = 0;

    if (row == n)
    {
        print_board(board, n);
        return;
    }

    while (col < n)
    {
        if (is_safe(board, row, col, n))
        {
            board[row][col] = 1;               // place la reine
            n_queens(n, row + 1, board);       // essaie la suivante
            board[row][col] = 0;               // backtrack
        }
        col++;
    }
}

int main (int argc, char *argv[])
{
    int n;
    int i;
    int y;
    int **uwu;

    i = 0;
    y = 0;

    if (argc != 2)
        return 1;
    n = atoi(argv[1]);
    uwu = malloc(sizeof(int *) * n);
    while (i < n)
    {
        uwu[i] = malloc(sizeof(int) * n);
        i++;
    }
    i = 0;
    while (i < n)
    {
        y = 0;
        while (y < n)
        {
            uwu[i][y] = 0;
            y++;
        }
        i++;
    }
    
    n_queens(n, 0, uwu);
}