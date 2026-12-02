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

void freeCurrentLevelMemory(MapTemplate& currentLevel);
void freeMapMemory(Map& map);

MapTemplate creatingNewCurrentLevel(const int& what_level_now, Player& player);
Map creatingNewMap(const MapTemplate& currentLevel);

Map copyGameMap(const Map& oldMap);
Map creatingNewMapOnCopy(const Map& copyOldMap, Player &player, Monsters& monsters);

Player checkPlayerPosition(const Player& player, Map& oldGameMap, Monsters& monsters);

void printMap(const Map& map);
