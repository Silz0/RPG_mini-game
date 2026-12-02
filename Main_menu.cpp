#include "Main_menu.h"

#include <iostream>
#include <conio.h>
#include <cstdlib>

int main_menu()
{
	std::cout << "\n===== Главное меню =====\n";
	std::cout << "\n1. Новая игра";
	std::cout << "\n2. Загрузить игру";
	std::cout << "\n3. Выход\n";
	
	int action = _getch();

	while (true)
	{
		if (action == 49) // key: 1
		{
			std::cout << "Действие 1";
			system("cls");
			return 1;
			break;
		}
		else if (action == 50) // key: 2
		{
			std::cout << "Действие 2";
			system("cls");
			return 2;
			break;
		}
		else if (action == 51) // key: 3
		{
			std::cout << "Действие 3";
			exit(0);
		}
		else
		{
			action = _getch();
		}
	}
}