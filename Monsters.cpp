#include "Monsters.h"
#include "Player.h"
#include "Inventory.h"
#include "Menu.h"

#include <vector>
#include <iostream>
#include <conio.h>
#include <cstdlib>

MapMonsters creatingNewMonsters(const int& what_level_now)
{
	MapMonsters newMonsters;

	newMonsters.monster[0].alive = true;
	newMonsters.monster[1].alive = true;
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

		newMonsters.monster[2].x = 11;
		newMonsters.monster[2].y = 10;
		newMonsters.monster[2].alive = true;
		break;

	default:
		std::cout << "\nОшибка! неверное значение уровня.\n";
		break;
	}

	return newMonsters;
}

Monster_Player_Inventory battleWithMonster(const Player& player, const MapMonster& monster, const Inventory& inventory, const int& what_level_now)
{
	Player fightPlayer = player;
	MapMonster mapMonster = monster;
	Inventory usedInventory = inventory;

	Monster fightMonster = MONSTER_TEMPLATES.at(what_level_now);

	std::cout << "======== Бой с монстром ======== \n";
	std::cout << fightMonster.name << "\r\033[15C" << fightPlayer.name << '\n';
	std::cout << "Хп: " << fightMonster.health << "\r\033[15C" << "Хп: " << fightPlayer.health << '\n';
	std::cout << "Урон: " << fightMonster.attack << "\r\033[15C" << "Урон: " << fightPlayer.attack << '\n';
	std::cout << "Защита: " << fightMonster.defense << "\r\033[15C" << "Защита: " << fightPlayer.defense << '\n';;

	while (true)
	{
		std::cout << "\nВыберите действие: ";
		std::cout << "\n1. Атаковать";
		std::cout << "\n2. Защищаться";
		std::cout << "\n3. Использовать предмет\n";

		int action = _getch();

		while (true)
		{
			if (action == key_1)
			{
				system("cls");
				playerAttack(action, fightPlayer, fightMonster);

				if (fightMonster.health == 0)
				{
					std::cout << "\nПобеда!\n\n";
					fightPlayer.experience += fightMonster.experience;
					mapMonster.alive = false;
					return { mapMonster, fightPlayer, usedInventory };
				}
				monsterAttack(action, fightPlayer, fightMonster);
				break;
			}
			else if (action == key_2)
			{
				system("cls");
				playerAttack(action, fightPlayer, fightMonster);
				monsterAttack(action, fightPlayer, fightMonster);
				break;
			}
			else if (action == key_3)
			{
				system("cls");
				usingItem(action, usedInventory, fightPlayer, fightMonster);

				monsterAttack(action, fightPlayer, fightMonster);
				break;
			}
			else
			{
				if (action != key_2)
				{
					action = _getch();
				}
				else
				{
					break;
				}
			}
		}
		if (fightPlayer.health == 0)
		{
			std::cout << "\nПоражение!\n";
			exit(0);
		}
	}
}

void playerAttack(const int& action, const Player& fightPlayer, Monster& fightMonster)
{
	int damage = fightPlayer.attack - fightMonster.defense;

	if (damage <= 0)
	{
		damage = 1;
	}
	else if (action == key_2)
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

void monsterAttack(const int& action, Player& fightPlayer, const Monster& fightMonster)
{
	int damage = fightMonster.attack - fightPlayer.defense;

	if (damage <= 0)
	{
		damage = 1;
	}
	else if (action == key_2)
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
	std::cout << "Хп: " << fightPlayer.health << '/' << fightPlayer.maxHealth << " -" << damage << '\n';
	std::cout << "Урон: " << fightPlayer.attack << '\n';
	std::cout << "Защита: " << fightPlayer.defense << '\n';
}

void usingItem(int& action, Inventory& usedInventory, Player& fightPlayer, const Monster& fightMonster)
{

	Inventory_Player inventory_player = inventoryInterface(usedInventory, fightPlayer);
	usedInventory = inventory_player.inventory;
	fightPlayer = inventory_player.player;


	std::cout << "======== Бой с монстром ======== \n";
	std::cout << "Ваш ход:\n";

}