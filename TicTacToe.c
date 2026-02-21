// implementation of Tic-Tac-Toe
// inspired by https://www.geeksforgeeks.org/blogs/implementation-of-tic-tac-toe-for-2-person-game-user-vs-user/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define side 3
#define name_length 50

void Show_Board(char board[side][side])
{
	printf("\n\n");
	for (int i = 0; i < side; i++)
	{
		printf("\t\t\t %c | %c | %c \n",
			   board[i][0], board[i][1], board[i][2]);
		if (i < 2)
		{
			printf("\t\t\t------------\n");
		}
	}
	printf("\n");
}

void showInstructions(void)
{
	printf("\t\t\t Tic-Tac-Toe\n\n");
	printf("Choose a cell numbered from 1 to 9 as below and play\n\n");
	printf("\t\t\t 1 | 2 | 3 \n");
	printf("\t\t\t------------\n");
	printf("\t\t\t 4 | 5 | 6 \n");
	printf("\t\t\t------------\n");
	printf("\t\t\t 7 | 8 | 9 \n\n");
	printf("-\t-\t-\t-\t-\t-\t-\t-\t-\t-\n\n");
}

void initialise(char board[side][side], char moves[])
{
	for (int i = 0; i < side; i++) {
		for (int j = 0; j < side; j++) {
			board[i][j] = ' ';
		}
	}
	for (int i = 0; i < side *side; i++) {
		moves[i] = i;
	}
}

void declare_winner (int turn, char player1[name_length], char player2[name_length])
{
	if (turn == 1) {
		printf( "%s has won\n", player1);
	}
	else {
		printf( "%s has won\n", player2);
	}
}

int row_crossed ( char board[side][side]) 
{
	for (int i = 0; i < side; i++) {
		if (board[i][0] == board[i][1] && board[i][0] == board[i][2] && board[i][0] != ' ') {
			return 1;
		}

	}
	return 0;
}

int column_crossed ( char board[side][side]) {
{
	for (int i = 0; i < side; i++) {
		if (board[0][i] == board[1][i] && board[0][i] == board[2][i] && board[0][i] != ' ')
			return 1;
		}

	}
	return 0;
}

int diagonal_crossed (char board[side][side])
{
	if (board[0][0]== board[1][1] && board[0][0] == board[2][2] && board[0][0] != ' ') {
		return 1;
	}

	if (board[0][2]== board[1][1] && board[0][2] == board[2][0] && board[0][2] != ' ') {
		return 1;
	}

	return 0;
}

int game_over (char board [side][side])
{
	return (row_crossed(board) || column_crossed(board) ||diagonal_crossed(board));
}

int valid_place (char board[side][side], int row, int column, char mark)
{
	if( row < 1 || row > 3 || column < 1 || column > 3) {
		return 0;
	}
	if (board[row-1][column-1] != ' ') return 0;
	board[row - 1][column - 1] = mark;
	return 1;
}

void TicTacToe_round(int turn, char player1[name_length], char player2[name_length]) 
{
	char board[side][side], moves[side * side];
	initialise(board, moves);
	showInstructions();
	int moveIndex = 0; //moveIndex created to check for draw
	int row, column;

	while ( game_over(board) ==0 && moveIndex != side * side) {
		char mark = (turn == 1) ? 'X' : 'O' ;
		char *name = (turn ==1) ? player1 : player2;
		while(1){
			printf("%s, please enter row and column in order to insert %c: \n", name, mark);
			scanf("%d %d", &row, &column);
			if (valid_place(board, row, column, mark)) {
				break;
			}
			printf("Invalid input. Please try again.\n");

		}
		Show_Board(board);
		moveIndex++;
		turn = (turn == 1) ? 2 : 1;
	} 
	if(!game_over(board) && moveIndex == side * side) {
		printf("Game over. It's a draw.");
	} else {
		turn = (turn == 1) ? 2 : 1;
		declare_winner(turn, player1, player2);
	}
}

int main(void)
{
	char player1[name_length], player2[name_length];
	printf("Enter name of first player :");
	scanf("%s", player1);
	printf("Enter name of second player :");
	scanf("%s", player2);

	srand((unsigned)time(NULL));
	int toss = rand() % 2;
	if (toss == 1) {
		printf("Player %s has won the toss!\n",player1);
		TicTacToe_round(1, player1, player2);
	} else {
		printf("Player %s has won the toss!\n",player2);
		TicTacToe_round(2, player1, player2);
	}
}