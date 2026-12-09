#include "Menu.h"

#include <iostream>
#include <conio.h>
#include <cstdlib>

int mainMenu()
{
	std::cout << "===== Главное меню =====\n";
	std::cout << "\n1. Новая игра";
	std::cout << "\n2. Загрузить игру";
	std::cout << "\n3. Выход\n";

	int action = _getch();

	while (true)
	{
		if (action == key_1)
		{
			system("cls");
			return 1;
			break;
		}
		else if (action == key_2)
		{
			system("cls");
			return 2;
			break;
		}
		else if (action == key_3)
		{
			exit(0);
		}
		else
		{
			action = _getch();
		}
	}
}

int controlsDescription()
{
	system("cls");
	std::cout << "===== Управление =====\n";
	std::cout << "\nДвижение: WASD или Стрелки";
	std::cout << "\nИнвентарь: I";
	std::cout << "\nХарактеристики: C";
	std::cout << "\n\nВыход (Esc): ";

	int pressed_key = _getch();

	while (true)
	{
		if (pressed_key == Esc)
		{
			return 0;
		}
		else
		{
			pressed_key = _getch();
		}
	}
}

int gameMenu()
{
	system("cls");
	std::cout << "===== Игровое меню =====\n";
	std::cout << "\n1. Продолжить";
	std::cout << "\n2. Сохранить";
	std::cout << "\n3. Главное меню";
	std::cout << "\n4. Управление\n";

	int action = _getch();

	while (true)
	{
		if (action == key_1)
		{
			return 1;
		}
		else if (action == key_2)
		{
			return 2;
		}
		else if (action == key_3)
		{
			return 3;
		}
		else if (action == key_4)
		{
			return 4;
		}
		else
		{
			action = _getch();
		}
	}
}

char which_key_pressed()
{
	int pressed_key = _getch();
	bool is_right_key = false;
	while (true)
	{
		if (pressed_key == 209 or pressed_key == 208)
		{
			int pressed_key_RU = _getch();
			pressed_key = (pressed_key << 8) | pressed_key_RU;
		}
		else if (pressed_key == 0 or pressed_key == 224)
		{
			int pressed_key_arrow = _getch();
			pressed_key = pressed_key_arrow;
		}

		switch (pressed_key)
		{
		case Esc:
			return 'E';

		case 'i': case 'I':
		case 0xD188: case 0xD0A8:
			return 'I';

		case 'c': case 'C':
		case 0xD181: case 0xD0A1:
			return 'C';


		case 'w': case 'W':
		case 0xD186: case 0xD0A6:
		case Key_up:
			return 'W';

		case 'a': case 'A':
		case 0xD184: case 0xD0A4:
		case Key_left:
			return 'A';

		case 's': case 'S':
		case 0xD18B: case 0xD0AB:
		case Key_down:
			return 'S';

		case 'd': case 'D':
		case 0xD0B2: case 0xD092:
		case Key_right:
			return 'D';

		default:
			pressed_key = _getch();
			break;
		}
	}
}