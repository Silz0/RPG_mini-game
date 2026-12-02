#pragma once
#include "Player.h"
#include "Monsters.h"
#include "Inventory.h"

struct MapLevel
{

};
struct MapTemplate
{
	const char** rawMap;
	int height;
	int width;
	int playerX;
	int playerY;
};
struct Map
{
	char** gameMap;
	int height;
	int width;
	int playerX;
	int playerY;
};

struct Map_Player
{
	Map gameMap;
	Player player;
};

enum struct Position
{
	Error = -1,
	Monster = 1,
	Item = 2,
	Exit = 3
};

void freeMapMemory(Map& map);

MapTemplate creatingNewCurrentLevel(const int& what_level_now, const Player& player);
Map creatingNewMap(const MapTemplate& currentLevel);

Map copyGameMap(const Map& oldMap);
Map_Player creatingNewMapOnCopy(const Map& copyOldMap, const Player &player, const MapMonsters& monsters, const MapItems& items, const Inventory& inventory, const bool& is_pressed_key_Esc_or_I);

bool checking_inventory_fill(const Inventory& inventory);

Player correctionPlayerPosition(const Player& player, const Map& oldGameMap);

Position what_player_on(const Player& player, const MapMonsters& monsters, const MapItems& items, const Map& gameMap);
int player_on_monster(const Player& player, const MapMonsters& monsters);
int player_on_item(const Player& player, const MapItems& items);

void printMap(const Map& map);
