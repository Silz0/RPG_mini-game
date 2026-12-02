#include "Monsters.h"
#include "Player.h"

#include <vector>
#include <iostream>
#include <conio.h>
#include <cstdlib>

Monsters creatingNewMonsters(const int& what_level_now)
{
	Monsters newMonsters;

	newMonsters.monster[0] = MONSTER_TEMPLATES.at(what_level_now);
	newMonsters.monster[1] = MONSTER_TEMPLATES.at(what_level_now);

	switch (what_level_now)
	{
	case 1:
		newMonsters.monster[0].x = 8;
		newMonsters.monster[0].y = 2;

		newMonsters.monster[1].x = 3;
		newMonsters.monster[1].y = 6;
		break;

	case 2:
		newMonsters.monster[0].x = 10;
		newMonsters.monster[0].y = 2;

		newMonsters.monster[1].x = 4;
		newMonsters.monster[1].y = 7;
		break;

	case 3:
		newMonsters.monster[0].x = 8;
		newMonsters.monster[0].y = 2;

		newMonsters.monster[1].x = 4;
		newMonsters.monster[1].y = 6;

		newMonsters.monster[2] = MONSTER_TEMPLATES.at(3);

		newMonsters.monster[2].x = 11;
		newMonsters.monster[2].y = 10;
		break;

	default:
		std::cout << "\nОшибка! неверное значение уровня.\n";
		break;
	}

	return newMonsters;
}

int player_on_monster(const Player& player, const Monsters& monsters)
{
	for (int i = 0; i < monsters.monster.size(); ++i)
	{
		if (player.y == monsters.monster[i].y and player.x == monsters.monster[i].x)
		{
			return monsters.monster[i].alive ? i : -1;
		}
	}
	return -1;
}

Monster_and_Player battleWithMonster(const Player& player, const Monster* monster, const int& what_level_now)
{
	Monster fightMonster;
	fightMonster = *monster;

	Player fightPlayer;
	fightPlayer = player;

	std::cout << "======== Бой с монстром ======== \n";
	std::cout << fightMonster.name << '\t' << '\t' << fightPlayer.name << '\n';
	std::cout << "Хп: " << fightMonster.health << '\t' << '\t' << "Хп: " << fightPlayer.health << '\n';
	std::cout << "Урон: " << fightMonster.attack << '\t' << (fightMonster.attack < 10 ? '\t' : '\0') << "Урон: " << fightPlayer.attack << '\n';
	std::cout << "Защита: " << fightMonster.defense << '\t' << "Защита: " << fightPlayer.defense << '\n';;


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

				player_attack(action, fightPlayer, fightMonster);

				if (fightMonster.health == 0)
				{
					std::cout << "\nПобеда!\n\n";
					fightPlayer.experience += fightMonster.experience;
					fightMonster.alive = false;
					return { fightMonster, fightPlayer };
				}
				break;
			}
			else if (action == 50)
			{
				system("cls");

				player_attack(action, fightPlayer, fightMonster);
				break;
			}
			else if (action == 51)
			{
				std::cout << "Действие 3\n";
				break;
			}
			else
			{
				if (action != 50)
				{
					action = _getch();
				}
				else
				{
					break;
				}
			}
		}

		monster_attack(action, fightPlayer, fightMonster);

		if (fightPlayer.health == 0)
		{
			std::cout << "\nПоражение!\n";
			exit(0);
		}
	}
}

void player_attack(const int& action, const Player& fightPlayer, Monster& fightMonster)
{
	int damage = fightPlayer.attack - fightMonster.defense;

	if (damage <= 0)
	{
		damage = 1;
	}
	else if (action == 50)
	{
		damage = 0;
	}
	else if ((fightMonster.health - damage) < 0)
	{
		damage = fightMonster.health;
		fightMonster.health = 0;
	}
	else
	{
		fightMonster.health -= damage;
	}

	std::cout << "======== Бой с монстром ======== \n";
	std::cout << "Ваш ход:\n";
	std::cout << fightMonster.name << '\n';
	std::cout << "Хп: " << fightMonster.health << '/' << fightMonster.maxHealth << " -" << damage << '\n';
	std::cout << "Урон: " << fightMonster.attack << '\n';
	std::cout << "Защита: " << fightMonster.defense << '\n';
}

void monster_attack(const int& action, Player& fightPlayer, const Monster& fightMonster)
{
	int damage = fightMonster.attack - fightPlayer.defense;

	if (damage <= 0)
	{
		damage = 1;
	}
	else if (action == 50)
	{
		damage = (fightMonster.attack + 2 - 1) / 2;
	}
	
	if ((fightPlayer.health - damage) < 0)
	{
		damage = fightPlayer.health;
		fightPlayer.health = 0;
	}
	else
	{
		fightPlayer.health -= damage;
	}

	std::cout << "\nХод монстра:\n";
	std::cout << fightPlayer.name << '\n';
	std::cout << "Хп: " << fightPlayer.health << '/' << fightPlayer.max_health << " -" << damage << '\n';
	std::cout << "Урон: " << fightPlayer.attack << '\n';
	std::cout << "Защита: " << fightPlayer.defense << '\n';
}