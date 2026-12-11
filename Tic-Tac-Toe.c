#include <stdio.h>
char board[3][3];
void initialize(){
   int count = 1;

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            board[i][j] = '0' + count;
            count++;
        }
    }
}

void display()
{
    printf("\n");

    for (int i = 0; i < 3; i++)
    {
        printf(" %c | %c | %c \n",
               board[i][0], board[i][1], board[i][2]);

        if (i < 2)
            printf("---|---|---\n");
    }
}

int checkWinner()
{
    for (int i = 0; i < 3; i++)
    {
        if (board[i][0] == board[i][1] &&
            board[i][1] == board[i][2])
            return 1;

        if (board[0][i] == board[1][i] &&
            board[1][i] == board[2][i])
            return 1;
    }

    if (board[0][0] == board[1][1] &&
        board[1][1] == board[2][2])
        return 1;

    if (board[0][2] == board[1][1] &&
        board[1][1] == board[2][0])
        return 1;

    return 0;
}

int main()
{
    int choice, moves = 0;
    char player = 'X';

    initialize();

    while (moves < 9)
    {
        display();

        printf("Player %c, enter position (1-9): ", player);
        scanf("%d", &choice);

        if (choice < 1 || choice > 9 ||
            board[(choice - 1) / 3][(choice - 1) % 3] == 'X' ||
            board[(choice - 1) / 3][(choice - 1) % 3] == 'O')
        {
            printf("Invalid move! Try again.\n");
            continue;
        }

        board[(choice - 1) / 3][(choice - 1) % 3] = player;
        moves++;

        if (checkWinner())
        {
            display();
            printf("Player %c wins!\n", player);
            return 0;
        }

        player = (player == 'X') ? 'O' : 'X';
    }

    display();
    printf("Game Draw!\n");

    return 0;
}
