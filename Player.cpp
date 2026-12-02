#include "Player.h"
#include "Map.h"

#include <iostream>
#include <string>
#include <conio.h>

Player create_player()
{
	std::string name;
	bool is_correct_name = false;
	do
	{
		std::cout << "\nВведите имя персонажа: ";
		getline(std::cin, name);
		if (name.size() > 20)
		{
			system("cls");
			std::cout << "\nИмя должно содержать не больше 20 букв!\n";
		}
		else
		{
			is_correct_name = true;

			for (int i = 0; i < name.size(); ++i)
			{
				if (!((name[i] >= 'a' and name[i] <= 'z') or (name[i] >= 'A' and name[i] <= 'Z') or name[i] == ' ' or name[i] == '_'))
				{
					system("cls");
					std::cout << "\nИмя должно содержать только буквы a-z или A-Z!\n";
					is_correct_name = false;
					break;
				}
			}
		}
	} while (!is_correct_name);
	
	system("cls");
	return { name, 1, 0, 100, 100, 12, 3, 1, 1 };
}

Player playerMovement(const Player &player, const char& pressed_key)
{
	Player newPlayer = player;
		switch (pressed_key)
		{
		case 'W':
			--newPlayer.y;
			break;

		case 'A':
			--newPlayer.x;
			break;

		case 'S':
			++newPlayer.y;
			break;

		case 'D':
			++newPlayer.x;
			break;

	return newPlayer;
}