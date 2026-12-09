#pragma once
#include "Player.h"
#include "Inventory.h"

#include <vector>
#include <string>
#include <map>

struct MapMonster
{
	int x;
	int y;
	bool alive;
};

struct Monster
{
	std::string name;
	int health;
	int maxHealth;
	int attack;
	int defense;
	int experience;
};

struct MapMonsters
{
	std::vector<MapMonster> monster{ 3 };
};

struct Monster_Player_Inventory
{
	MapMonster monster;
	Player player;
	Inventory inventory;

};

const std::map<int, Monster> MONSTER_TEMPLATES =
{
	{ 1,{ "Крыса", 24, 24, 8, 1, 20 } },
	{ 2,{ "Скелет", 40, 40, 11, 2, 30 } },
	{ 3,{ "Страж", 55, 55, 14, 3, 35 } }
};

MapMonsters creatingNewMonsters(const int& what_level_now, std::string& errors);

Monster_Player_Inventory battleWithMonster(const Player& player, const MapMonster& monster, const Inventory& inventory, const int& what_level_now);

std::string playerAttack(const int& action, const Player& fightPlayer, Monster& fightMonster);
std::string monsterAttack(const int& action, Player& fightPlayer, const Monster& fightMonster);
Item usingItem(int& action, Inventory& usedInventory, Player& fightPlayer, const Monster& fightMonster, std::string& errors);