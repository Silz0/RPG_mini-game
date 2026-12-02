#pragma once
#include "Player.h"
#include "Monsters.h"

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

void freeMapMemory(Map& map);

MapTemplate creatingNewCurrentLevel(const int& what_level_now, const Player& player);
Map creatingNewMap(const MapTemplate& currentLevel);

Map copyGameMap(const Map& oldMap);
Map creatingNewMapOnCopy(const Map& copyOldMap, const Player &player, const Monsters& monsters);

Player correctionPlayerPosition(const Player& player, const Map& oldGameMap);

void printMap(const Map& map);
