#include "Player.h"
#include "Map.h"
#include "Menu.h"

#include <iostream>
#include <string>
#include <conio.h>
#include <format>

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

Player playerMovement(const Player& player, const char& pressed_key)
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

	std::string experienceLevelLine;
	if (player.level == 1)
	{
		experienceLevelLine = std::format("{}/{}", player.experience, 40);
	}
	else if (player.level == 2)
	{
		experienceLevelLine = std::format("{}/{}", player.experience, 100);
	}
	else if (player.level == 3)
	{
		experienceLevelLine = std::to_string(player.experience);
	}
	std::cout << "===== Характеристики " << player.name << " =====";
	std::cout << "\nИмя: " << player.name;
	std::cout << "\nУровень: " << player.level;
	std::cout << "\nОпыт: " << experienceLevelLine;
	std::cout << "\nЗдоровье: " << player.health << '/' << player.maxHealth;
	std::cout << "\nУрон: " << player.attack;
	std::cout << "\nЗащита: " << player.defense;
	std::cout << "\nx: " << player.x;
	std::cout << "\ny: " << player.y;

	std::cout << "\n\nВыход (Esc): ";

	int pressed_key = _getch();

	while (true)
	{
		if (pressed_key == 209 or pressed_key == 208)
		{
			int pressed_key_RU = _getch();
			pressed_key = (pressed_key << 8) | pressed_key_RU;
		}

		if (pressed_key == Esc or pressed_key == 'c' or pressed_key == 'C' or pressed_key == 0xD181 or pressed_key == 0xD0A1)
		{
			return 0;
		}
		else
		{
			pressed_key = _getch();
		}
	}
}

Player playerLevelCalculation(const Player& player)
{
	Player newPlayer = player;

	if (newPlayer.level == 1 and newPlayer.experience >= 40)
	{
		newPlayer.experience -= 40;
		++newPlayer.level;

		newPlayer.maxHealth += 20;
		newPlayer.attack += 3;
		++newPlayer.defense;
	}
	else if (newPlayer.level == 2 and newPlayer.experience >= 100)
	{
		newPlayer.experience -= 100;
		++newPlayer.level;

		newPlayer.maxHealth += 20;
		newPlayer.attack += 3;
		++newPlayer.defense;
	}
	return newPlayer;
}

Player playerStartingPosition(const Player& player)
{
	Player newPlayer = player;
	newPlayer.x = 1;
	newPlayer.y = 1;

	return newPlayer;
}