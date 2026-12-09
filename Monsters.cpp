#include "Monsters.h"
#include "Player.h"
#include "Inventory.h"
#include "Menu.h"

#include <vector>
#include <iostream>
#include <conio.h>
#include <cstdlib>
#include <format>

MapMonsters creatingNewMonsters(const int& what_level_now, std::string& errors)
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
		errors = "\nОшибка! неверное значение уровня.\n";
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

	std::string errors = "";

	std::cout << "======== Бой с монстром ======== \n";
	std::cout << fightPlayer.name << "\r\033[15C" << fightMonster.name << '\n';
	std::cout << "Хп: " << fightPlayer.health << '/' << fightPlayer.maxHealth << "\r\033[15C" << "Хп: " << fightMonster.health << '/' << fightMonster.maxHealth << '\n';
	std::cout << "Урон: " << fightPlayer.attack << "\r\033[15C" << "Урон: " << fightMonster.attack << '\n';
	std::cout << "Защита: " << fightPlayer.defense << "\r\033[15C" << "Защита: " << fightMonster.defense << '\n';

	while (true)
	{
		std::cout << "\nВыберите действие: ";
		std::cout << "\n1. Атаковать";
		std::cout << "\n2. Защищаться";
		std::cout << "\n3. Использовать предмет\n";

		std::string healthMonsterLine = std::format("{}/{}", fightMonster.health, fightMonster.maxHealth);
		std::string healthPlayerLine = std::format("{}/{}", fightPlayer.health, fightPlayer.maxHealth);
		std::string attackPlayerLine = std::to_string(fightPlayer.attack);

		int action = _getch();
		while (true)
		{
			if (action == 209 or action == 208)
			{
				int pressed_key_RU = _getch();
				action = (action << 8) | pressed_key_RU;
			}

			if (action == key_1)
			{

				healthMonsterLine = playerAttack(action, fightPlayer, fightMonster);
				healthPlayerLine = monsterAttack(action, fightPlayer, fightMonster);
				break;
			}
			else if (action == key_2)
			{
				healthMonsterLine = playerAttack(action, fightPlayer, fightMonster);
				healthPlayerLine = monsterAttack(action, fightPlayer, fightMonster);
				break;
			}
			else if (action == key_3 or action == 'i' or action == 'I' or action == 0xD188 or action == 0xD0A8)
			{
				Item usedItem = usingItem(action, usedInventory, fightPlayer, fightMonster, errors);
				if (usedItem.valueType == "Урон")
				{
					attackPlayerLine = std::format("{} +{}", fightPlayer.attack, usedItem.value);
				}
				else if (usedItem.name == "")
				{
					break;
				}
				healthPlayerLine = monsterAttack(action, fightPlayer, fightMonster);
				break;
			}
			else
			{
				action = _getch();
			}
		}

		system("cls");
		std::cout << "======== Бой с монстром ======== \n";
		std::cout << fightPlayer.name << "\r\033[15C" << fightMonster.name << '\n';
		std::cout << "Хп: " << healthPlayerLine << "\r\033[15C" << "Хп: " << healthMonsterLine << '\n';
		std::cout << "Урон: " << attackPlayerLine << "\r\033[15C" << "Урон: " << fightMonster.attack << '\n';
		std::cout << "Защита: " << fightPlayer.defense << "\r\033[15C" << "Защита: " << fightMonster.defense << '\n';

		std::cout << errors;
		errors = "";

		if (fightMonster.health == 0)
		{
			std::cout << "\nПобеда!\n\n";
			mapMonster.alive = false;

			fightPlayer.experience += fightMonster.experience;
			fightPlayer = playerLevelCalculation(fightPlayer);
			return { mapMonster, fightPlayer, usedInventory };
		}
		if (fightPlayer.health == 0)
		{
			std::cout << "\nПоражение!\n";
			exit(0);
		}
	}
}

std::string playerAttack(const int& action, const Player& fightPlayer, Monster& fightMonster)
{
	int damage = fightPlayer.attack - fightMonster.defense;
	if (damage <= 0)
	{
		damage = 1;
	}
	else if (action == key_2)
	{
		damage = 0;
		return std::format("{}/{}", fightMonster.health, fightMonster.maxHealth);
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

	return std::format("{}/{} -{}", fightMonster.health, fightMonster.maxHealth, damage);
}

std::string monsterAttack(const int& action, Player& fightPlayer, const Monster& fightMonster)
{
	int damage = fightMonster.attack - fightPlayer.defense;

	if (action == key_2)
	{
		damage = ((fightMonster.attack + 2 - 1) / 2) - fightPlayer.defense;
	}

	if (damage <= 0)
	{
		damage = 1;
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

	return std::format("{}/{} -{}", fightPlayer.health, fightPlayer.maxHealth, damage);
}

Item usingItem(int& action, Inventory& usedInventory, Player& fightPlayer, const Monster& fightMonster, std::string& errors)
{
	usedInventory = positionItemCorrection(usedInventory);
	Inventory_Player_and_usedItem inventory_player_and_usetItem = inventoryInterface(usedInventory, fightPlayer, errors);
	usedInventory = inventory_player_and_usetItem.inventory;
	fightPlayer = inventory_player_and_usetItem.player;

	std::string attackPlayerLine;
	return inventory_player_and_usetItem.usedItem;
}