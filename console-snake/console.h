#pragma once

#include<windows.h>
#include<random>
#include<chrono>

class Console {
public:
	HANDLE hOutput, hInput; //handlers
	CONSOLE_SCREEN_BUFFER_INFO csbi; //store information about the console screen
	SHORT width, hight;

	Console();

	COORD randomize();
	
	WORD get_input();
	void draw_character(COORD pos, char c, WORD attr = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
	void clear();
};

