#include "Monsters.h"
#include "Player.h"

#include <vector>
#include <iostream>

Monsters creatingNewMonsters(const int &what_level_now)
{
	Monsters newMonsters;

	switch (what_level_now)
	{
	case 1:
		newMonsters.monsters[0].x = 8;
		newMonsters.monsters[0].y = 2;

		newMonsters.monsters[1].x = 3;
		newMonsters.monsters[1].y = 6;
		break;

	case 2:
		newMonsters.monsters[0].x = 10;
		newMonsters.monsters[0].y = 2;

		newMonsters.monsters[1].x = 4;
		newMonsters.monsters[1].y = 7;
		break;

	case 3:
		newMonsters.monsters[0].x = 8;
		newMonsters.monsters[0].y = 2;

		newMonsters.monsters[1].x = 4;
		newMonsters.monsters[1].y = 6;

		newMonsters.monsters[2].x = 11;
		newMonsters.monsters[2].y = 10;
		newMonsters.monsters[2].alive = true;
		break;

	default:
		std::cout << "\nОшибка! неверное значение уровня.\n";
		break;
	}
	newMonsters.monsters[0].alive = true;
	newMonsters.monsters[1].alive = true;

	return newMonsters;
}

int player_on_monster(const Player& player, const Monsters& monsters)
{
	for (int i = 0; i < monsters.monsters.size(); ++i)
	{
		if (player.y == monsters.monsters[i].y and player.x == monsters.monsters[i].x)
		{
			return monsters.monsters[i].alive ? i : -1;
		}
	}
	return -1;
}

void battleWithMonster(const Player& player, const Monster* monster,const int &what_level_now)
{
	Monster_to_attack levelMonster;
	switch (what_level_now)
	{
	case 1:
		levelMonster = { "Крыса", 24, 8, 1, 20 };
		break;

	case 2:
		levelMonster = { "Скелет", 40, 11, 2, 30 };
		break;

	case 3:
		levelMonster = { "Страж", 55, 14, 3, 35 };
		break;
	
	default:
		std::cout << "\nОшибка! Неверный уровень карты.\n";
		break;
	}


	std::cout << '\n' << levelMonster.name << '\n';
}