#include "Player.h"
#include "Map.h"
#include "Menu.h"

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
	}
	return newPlayer;
}

int playerStatsInterface(const Player& player)
{
	system("cls");

	std::cout << "===== Характеристики " << player.name << " =====";
	std::cout << "\nИмя: " << player.name;
	std::cout << "\nУровень: " << player.level;
	std::cout << "\nОпыт: " << player.experience;
	std::cout << "\nЗдоровье: " << player.health << '/' << player.maxHealth;
	std::cout << "\nУрон: " << player.attack;
	std::cout << "\nЗащита: " << player.defense;
	std::cout << "\nx: " << player.x;
	std::cout << "\ny: " << player.y;

	std::cout << "\n\nВыход (Esc): ";

	int action = _getch();

	while (true)
	{
		if (action == Esc)
		{
			return 0;
		}
		else
		{
			action = _getch();
		}
	}
}

Player playerStartingPosition(const Player& player)
{
	Player newPlayer = player;
	newPlayer.x = 1;
	newPlayer.y = 1;

	return newPlayer;
}