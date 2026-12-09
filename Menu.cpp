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

int gameMenu()
{
	system("cls");
	std::cout << "\n===== Игровое меню =====\n";
	std::cout << "\n1. Продолжить";
	std::cout << "\n2. Сохранить";
	std::cout << "\n3. Главное меню\n";

	int action = _getch();

	while (true)
	{
		if (action == key_1)
		{
			std::cout << "Продолжить";
			system("cls");
			return 1;
			break;
		}
		else if (action == key_2)
		{
			std::cout << "Сохранить";
			system("cls");
			return 2;
			break;
		}
		else if (action == key_3)
		{
			std::cout << "Главное меню";
			return 3;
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
			return 'W';

		case 'a': case 'A':
		case 0xD184: case 0xD0A4:
			return 'A';

		case 's': case 'S':
		case 0xD18B: case 0xD0AB:
			return 'S';

		case 'd': case 'D':
		case 0xD0B2: case 0xD092:
			return 'D';

		default:
			pressed_key = _getch();
			break;
		}
	}
}