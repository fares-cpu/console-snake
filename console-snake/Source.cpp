
#include"console.h"
#include<vector>
#include <thread>
#include<iostream>

bool isRunning = true;


Console console = Console();

enum Direction {
	STILL, UP, DOWN, LEFT, RIGHT
};

struct Apple {
	COORD pos = console.randomize();
	char sym = '*';
};

struct Snake {
	short length;
	std::vector<COORD> pos;
	Direction dir;
	char head = '@';
	char tail = 'o';

	Snake(const Console& console) {
		length = 2;
		COORD head = { console.width / 2, console.hight / 2 };
		COORD tail = { head.X - 2, head.Y };
		pos.push_back(head);
		pos.push_back(tail);
		dir = STILL;
	}

	bool isEat(Apple apple) {
		if (pos[0].X == apple.pos.X && pos[0].Y == apple.pos.Y) {
			return true;
		}
		else return false;
	}
};





Snake snake(console);

Apple apple;

void handleInput() {
	char input = console.get_input();

	switch (input) {
	case 'W': if (snake.dir != DOWN ) snake.dir = UP;    break;
	case 'S': if (snake.dir != UP   ) snake.dir = DOWN;  break;
	case 'A': if (snake.dir != RIGHT) snake.dir = LEFT;  break;
	case 'D': if (snake.dir != LEFT ) snake.dir = RIGHT; break;
	case 'P': isRunning = false; break;
	}
	
}
bool checkGameOver() {
	bool gameover = snake.pos[0].X < 0 || snake.pos[0].X > console.width ||
		snake.pos[0].Y < 0 || snake.pos[0].Y > console.hight;
	for (int i = 1; i < snake.length; i++) {
		if (snake.pos[0].X == snake.pos[i].X && snake.pos[0].Y == snake.pos[i].Y) gameover = true;
	}
	return gameover;
}
void update() {
	if (checkGameOver()) {
		system("cls");
		std::cout << "gameOver" << std::endl;
		std::exit(1);
	}
	if (snake.dir != STILL) {

		COORD snake_last = snake.pos[snake.length - 1];

		for (int i = snake.length - 1; i > 0; i--)
			snake.pos[i] = snake.pos[i - 1];

		switch (snake.dir) {
		case UP:    snake.pos[0].Y -= 1; break;
		case DOWN:  snake.pos[0].Y += 1; break;
		case LEFT:  snake.pos[0].X -= 2; break;
		case RIGHT: snake.pos[0].X += 2; break;
		default: break;
		}
		if (snake.isEat(apple)) {
			snake.pos.push_back(snake_last);
			snake.length++;
			//apple handling
			apple.pos = console.randomize();
			for (int i = 0; i < snake.length; i++) {
				if (apple.pos.X == snake.pos[i].X && apple.pos.Y == snake.pos[i].Y) {
					apple.pos = console.randomize();
					i = 0;
				}
			}
		}
	}
}
void draw() {
	console.draw_character(snake.pos[0], snake.head);

	for (int i = 1; i < snake.length; i++)
		console.draw_character(snake.pos[i], snake.tail);

	console.draw_character(apple.pos, apple.sym);
}

void loopItAll() {
	handleInput();
	update();
	console.clear();
	draw();
	std::this_thread::sleep_for(std::chrono::milliseconds(120));
	
}

int main() {
	while (isRunning) {
		loopItAll();
	}

	return 0;
}