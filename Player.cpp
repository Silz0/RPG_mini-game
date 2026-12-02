#include "Player.h"
#include "Map.h"

#include <iostream>
#include <string>
#include <conio.h>

Player create_player()
{
	std::string name;
	std::cout << "\nВведите имя персонажа: ";
	getline(std::cin, name);
	return { name, 1, 0, 100, 100, 12, 3, 1, 1 };
}

Player playerMovement(const Player &player)
{
	Player newPlayer;
	newPlayer.name = player.name;
	newPlayer.level = player.level;
	newPlayer.experience = player.experience;
	newPlayer.health = player.health;
	newPlayer.max_health = player.max_health;
	newPlayer.attack = player.attack;
	newPlayer.defense = player.defense;
	newPlayer.x = player.x;
	newPlayer.y = player.y;

	int pressedKey = _getch();
	bool is_right_key = false;
	do
	{
		if (pressedKey == 209 or pressedKey == 208)
		{
			int pressedKey_RU = _getch();
			pressedKey = (pressedKey << 8) | pressedKey_RU;
		}

		switch (pressedKey)
		{
		case 27:
			std::cout << "Главное меню\n";
			is_right_key = true;
			break;

		case 'w': case 'W':
		case 0xD186: case 0xD0A6:
			--newPlayer.y;
			std::cout << "Клавиша W\n";
			is_right_key = true;
			break;

		case 'a': case 'A':
		case 0xD184: case 0xD0A4:
			--newPlayer.x;
			std::cout << "Клавиша A\n";
			is_right_key = true;
			break;

		case 's': case 'S':
		case 0xD18B: case 0xD0AB:
			++newPlayer.y;
			std::cout << "Клавиша S\n";
			is_right_key = true;
			break;

		case 'd': case 'D':
		case 0xD0B2: case 0xD092:
			++newPlayer.x;
			std::cout << "Клавиша D\n";
			is_right_key = true;
			break;

		default:
			std::cout << "Ошибка!\n";
			pressedKey = _getch();
			break;
		}
	} while (is_right_key != true);

	return newPlayer;
}