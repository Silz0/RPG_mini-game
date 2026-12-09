#pragma once

enum Key
{
	key_1 = 49,
	key_2 = 50,
	key_3 = 51,
	key_4 = 52,

	Key_up = 72,
	Key_left = 75,
	Key_down = 80,
	Key_right = 77,

	Esc = 27
};

int mainMenu();
char which_key_pressed();
int gameMenu();
int controlsDescription();