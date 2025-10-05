#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 15

void draw(int ball_x, int ball_y, int pad1_y, int pad2_y, int score1, int score2) {
	system("clear");
	for (int y = 0; y < HEIGHT; y++) {
		for (int x = 0; x < WIDTH; x++) {
			if (x == 0 && y >= pad1_y && y < pad1_y + 3)
				printf("|");
			else if (x == WIDTH - 1 && y >= pad2_y && y < pad2_y + 3)
				printf("|");
			else if (x == ball_x && y == ball_y)
				printf("O");
			else if (x == WIDTH / 2)
				printf(":");
			else
				printf(" ");
		}
		printf("\n");
	}
	printf("Player 1: %d   Player 2: %d\n", score1, score2);
	printf("W/S - вверх/вниз (левый), O/L - вверх/вниз (правый), Q - выход\n");
}

void set_conio_terminal_mode() {
	struct termios new_termios;
	tcgetattr(0, &new_termios);
	new_termios.c_lflag &= ~(ICANON | ECHO);
	tcsetattr(0, TCSANOW, &new_termios);
}

void reset_terminal_mode() {
	struct termios term;
	tcgetattr(0, &term);
	term.c_lflag |= ICANON | ECHO;
	tcsetattr(0, TCSANOW, &term);
}

int kbhit() {
	struct termios oldt, newt;
	int ch;
	int oldf;

	tcgetattr(STDIN_FILENO, &oldt);
	newt = oldt;
	newt.c_lflag &= ~(ICANON | ECHO);
	tcsetattr(STDIN_FILENO, TCSANOW, &newt);
	oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
	fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

	ch = getchar();

	tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
	fcntl(STDIN_FILENO, F_SETFL, oldf);

	if (ch != EOF) {
		ungetc(ch, stdin);
		return 1;
	}

	return 0;
}

int main() {
	int ball_x = WIDTH / 2, ball_y = HEIGHT / 2;
	int ball_dx = 1, ball_dy = 1;
	int pad1_y = HEIGHT / 2 - 1, pad2_y = HEIGHT / 2 - 1;
	int score1 = 0, score2 = 0;
	char c;
	set_conio_terminal_mode();

	while (1) {
		draw(ball_x, ball_y, pad1_y, pad2_y, score1, score2);
		usleep(60000);

		if (kbhit()) {
			c = getchar();
			if (c == 'q' || c == 'Q') break;
			if (c == 'w' || c == 'W') if (pad1_y > 0) pad1_y--;
			if (c == 's' || c == 'S') if (pad1_y < HEIGHT - 3) pad1_y++;
			if (c == 'o' || c == 'O') if (pad2_y > 0) pad2_y--;
			if (c == 'l' || c == 'L') if (pad2_y < HEIGHT - 3) pad2_y++;
		}

		ball_x += ball_dx;
		ball_y += ball_dy;

		if (ball_y <= 0 || ball_y >= HEIGHT - 1) ball_dy = -ball_dy;

		if (ball_x == 1) {
			if (ball_y >= pad1_y && ball_y < pad1_y + 3) {
				ball_dx = -ball_dx;
			} else {
				score2++;
				ball_x = WIDTH / 2;
				ball_y = HEIGHT / 2;
				ball_dx = 1;
				ball_dy = (rand() % 2) ? 1 : -1;
			}
		}
		if (ball_x == WIDTH - 2) {
			if (ball_y >= pad2_y && ball_y < pad2_y + 3) {
				ball_dx = -ball_dx;
			} else {
				score1++;
				ball_x = WIDTH / 2;
				ball_y = HEIGHT / 2;
				ball_dx = -1;
				ball_dy = (rand() % 2) ? 1 : -1;
			}
		}
	}
	reset_terminal_mode();
	printf("\nИгра окончена! Счёт: %d - %d\n", score1, score2);
	return 0;
}
