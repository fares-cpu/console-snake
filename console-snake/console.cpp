#include"console.h"

Console::Console() {
	//initializing member variables
	hOutput = GetStdHandle(STD_OUTPUT_HANDLE);
	hInput = GetStdHandle(STD_INPUT_HANDLE);
	GetConsoleScreenBufferInfo(hOutput, &csbi);
	width = csbi.srWindow.Right - csbi.srWindow.Left + 1;
	hight = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
	//intializing console
	//hiding cursor
	CONSOLE_CURSOR_INFO cursorInfo;
	GetConsoleCursorInfo(hOutput, &cursorInfo);
	cursorInfo.bVisible = FALSE;
	SetConsoleCursorInfo(hOutput, &cursorInfo);
	//setting input mode
	DWORD mode;
	GetConsoleMode(hInput, &mode);
	mode &= ~(ENABLE_LINE_INPUT | ENABLE_ECHO_INPUT);
	mode |= ENABLE_EXTENDED_FLAGS;
	SetConsoleMode(hInput, mode);
}

WORD Console::get_input() {
	INPUT_RECORD input;
	DWORD count;

	while (PeekConsoleInput(hInput, &input, 1, &count) && count > 0) {
		ReadConsoleInput(hInput, &input, 1, &count);
		if (input.EventType == KEY_EVENT && input.Event.KeyEvent.bKeyDown)
			return input.Event.KeyEvent.wVirtualKeyCode;
	}
}

void Console::draw_character(COORD pos, char c, WORD attr) {
	DWORD written;
	WriteConsoleOutputCharacterA(hOutput, &c, 1, pos, &written);
	WriteConsoleOutputAttribute(hOutput, &attr, 1, pos, &written);
}

void Console::clear() {
	DWORD written;
	COORD origin = { 0, 0 };
	DWORD size = csbi.dwSize.X * csbi.dwSize.Y;

	FillConsoleOutputCharacterA(hOutput, ' ', size, origin, &written);
	FillConsoleOutputAttribute(hOutput, csbi.wAttributes, size, origin, &written);
}

COORD Console::randomize() {
	unsigned seed = std::chrono::high_resolution_clock::now().time_since_epoch().count();
	std::mt19937 rng(seed);
	std::uniform_int_distribution<int> distWidth(0, width - 1);
	std::uniform_int_distribution<int> distHight(0, hight - 1);
	COORD r = { distWidth(rng), distHight(rng)};
	if (r.X % 2 != 0) r.X++;
	return r;
}