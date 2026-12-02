#include "Monsters.h"
#include "Player.h"

#include <vector>
#include <iostream>
#include <conio.h>
#include <cstdlib>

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

Monster_and_Player battleWithMonster(const Player& player, const Monster* monster ,const int &what_level_now)
{
	Monster_to_attack levelMonster;

	Player fightPlayer;
	fightPlayer = player;

	Monster fightMonster;
	fightMonster.x = monster->x;
	fightMonster.y = monster->y;
	fightMonster.alive = monster->alive;

	switch (what_level_now)
	{
	case 1:
		levelMonster = { "Крыса", 24, 24, 8, 1, 20 };
		break;

	case 2:
		levelMonster = { "Скелет", 40, 40, 11, 2, 30 };
		break;

	case 3:
		levelMonster = { "Страж", 55, 55, 14, 3, 35 };
		break;
	
	default:
		std::cout << "\nОшибка! Неверный уровень карты.\n";
		break;
	}

	system("cls");
	std::cout << "======== Бой с монстром ======== \n";
	std::cout << levelMonster.name << '\t' << "   " << fightPlayer.name << '\n';
	std::cout << "Хп: " << levelMonster.health << '\t' << "   " << "Хп: " << fightPlayer.health << '\n';
	std::cout << "Урон: " << levelMonster.attack << '\t' << "   " << "Урон: " << fightPlayer.attack << '\n';

	while (true)
	{
		std::cout << "\nВыберите действие: ";
		std::cout << "\n1. Атаковать";
		std::cout << "\n2. Защищаться";
		std::cout << "\n3. Использовать предмет\n";

		int action = _getch();
		while (true)
		{
			if (action == 49)
			{
				system("cls");

				player_attack(fightPlayer, levelMonster);
				if (levelMonster.health == 0)
				{
					std::cout << "\nПобеда!\n\n";
					fightMonster.alive = false;
					return { fightMonster, fightPlayer };
				}
				break;
			}
			else if (action == 51)
			{
				std::cout << "Действие 3\n";
				break;
			}
			else
			{
				action = _getch();
			}
		}

		monster_attack(action, fightPlayer, levelMonster);
	}
}

void player_attack(const Player& fightPlayer, Monster_to_attack& levelMonster)
{
	int damage = fightPlayer.attack - levelMonster.protection;
	if (damage <= 0)
	{
		damage = 1;
	}
	if ((levelMonster.health - damage) < 0)
	{
		damage = levelMonster.health;
		levelMonster.health = 0;
	}
	else
	{
		levelMonster.health -= damage;
	}

	std::cout << "======== Бой с монстром ======== \n";
	std::cout << "Ваш ход:\n";
	std::cout << levelMonster.name << '\n';
	std::cout << "Хп: " << levelMonster.health << '/' << levelMonster.max_health << " -" << damage << '\n';
	std::cout << "Урон: " << levelMonster.attack << '\n';
}

void monster_attack(int& action, Player& fightPlayer, const Monster_to_attack& levelMonster)
{
	int damage = levelMonster.attack;
	if (action == 50)
	{
		damage = (levelMonster.attack + 2 - 1) / 2;
	}
	fightPlayer.health -= damage;

	std::cout << "\nХод монстра:\n";
	std::cout << fightPlayer.name << '\n';
	std::cout << "Хп: " << fightPlayer.health << '/' << fightPlayer.max_health << " -" << damage << '\n';
	std::cout << "Урон: " << fightPlayer.attack << '\n';
}