#include "Map.h"

#include <iostream>

Map creatingNewMap(const MapTemplate &currentLevel)
{
	Map newMap;
	newMap.height = currentLevel.height;
	newMap.width = currentLevel.width;

	newMap.gameMap = new char* [newMap.height];
	for (int i = 0; i < newMap.height; ++i)
	{
		newMap.gameMap[i] = new char[newMap.width];
		for (int j = 0; j < newMap.width; ++j)
		{
			newMap.gameMap[i][j] = currentLevel.rawMap[i][j];
		}
	}
	return newMap;
}

void printMap(const Map &map)
{
	for (int i = 0; i < map.height; ++i)
	{
		for (int j = 0; j < map.width; ++j)
		{
			std::cout << map.gameMap[i][j];
		}
	}
}

void freeGameMapMemory(Map &map)
{
	if (map.gameMap != nullptr)
	{
		for (int i = 0; i < map.height; ++i)
		{
			delete[] map.gameMap[i];
		}
		delete map.gameMap;
		map.gameMap = nullptr;
	}
}