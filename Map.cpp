#include "Map.h"
#include "Player.h"

#include <iostream>

MapTemplate creatingNewCurrentLevel(const int& what_level_now, Player &player)
{
	static const char* MapLevel_1[] = {
		{ "############" },
		{ "#P...#.....#" },
		{ "#.#..#..M..#" },
		{ "#.#.....#..#" },
		{ "#...I##....#" },
		{ "##.....#...#" },
		{ "#..M......E#" },
		{ "############" }
	};
	static const char* MapLevel_2[] = {
		{ "##############" },
		{ "#P.....#.....#" },
		{ "#.###..#..M..#" },
		{ "#...#.....#..#" },
		{ "#.#...##.....#" },
		{ "#...I....#...#" },
		{ "#.##..#...#..#" },
		{ "#...M....#...#" },
		{ "#..........E.#" },
		{ "##############" }

	};
	static const char* MapLevel_3[] = {
		{ "################" },
		{ "#P...#.........#" },
		{ "#.#..#..M......#" },
		{ "#.#......##....#" },
		{ "#...##.........#" },
		{ "##......I..#...#" },
		{ "#...M..##......#" },
		{ "#......#.......#" },
		{ "#..##......#...#" },
		{ "#......I.......#" },
		{ "#..........M.E.#" },
		{ "################" }
	};

	MapTemplate newCurrentLevel;
	newCurrentLevel.playerX = player.x;
	newCurrentLevel.playerY = player.y;

	switch (what_level_now)
	{
	case 1:
		newCurrentLevel.rawMap = (const char**)MapLevel_1;
		newCurrentLevel.height = 8;
		newCurrentLevel.width = 12;
		break;

	case 2:
		newCurrentLevel.rawMap = (const char**)MapLevel_2;
		newCurrentLevel.height = 10;
		newCurrentLevel.width = 14;
		break;

	case 3:
		newCurrentLevel.rawMap = (const char**)MapLevel_3;
		newCurrentLevel.height = 12;
		newCurrentLevel.width = 16;
		break;

	default: 
		std::cout << "\nОшибка creatingNewCurrentLevel!\n";
		break;
	}
	return newCurrentLevel;
}
  
void freeMapMemory(Map& map)
{
	if (map.gameMap != nullptr)
	{
		for (int i = 0; i < map.height; ++i)
		{
			delete[] map.gameMap[i];
		}
		delete[] map.gameMap;
		map.gameMap = nullptr;
		map.playerX = 0;
		map.playerY = 0;
	}
}

Map creatingNewMap(const MapTemplate &currentLevel)
{
	Map newMap;
	newMap.height = currentLevel.height;
	newMap.width = currentLevel.width;
	newMap.playerX = currentLevel.playerY;
	newMap.playerY = currentLevel.playerX;

	bool is_movement_to_wall = false;
	if (currentLevel.rawMap[newMap.playerX][newMap.playerY] == '#')
	{
		std::cout << "\nНельзя пройти через стены!\n";
		is_movement_to_wall = true;
	}

	newMap.gameMap = new char* [newMap.height];
	for (int i = 0; i < newMap.height; ++i)
	{
		newMap.gameMap[i] = new char[newMap.width];
		for (int j = 0; j < newMap.width; ++j)
		{
			if (currentLevel.rawMap[i][j] == 'P')
			{
				if (is_movement_to_wall)
				{
					newMap.gameMap[i][j] = 'P';
				}
				else
				{
					newMap.gameMap[i][j] = '.';
				}
			}
			else if (i == newMap.playerX and j == newMap.playerY)
			{
				if (is_movement_to_wall)
				{
					newMap.gameMap[i][j] = '#';
				}
				else
				{
					newMap.gameMap[i][j] = 'P';
				}
			}
			else
			{
				newMap.gameMap[i][j] = currentLevel.rawMap[i][j];
			}
		}
	}
	return newMap;
}

Map copyGameMap(const Map& oldMap)
{
	Map copyOldMap;
	copyOldMap.height = oldMap.height;
	copyOldMap.width = oldMap.width;
	copyOldMap.playerX = oldMap.playerY;
	copyOldMap.playerY = oldMap.playerX;

	copyOldMap.gameMap = new char* [copyOldMap.height];
	for (int i = 0; i < copyOldMap.height; ++i)
	{
		copyOldMap.gameMap[i] = new char[copyOldMap.width];
		for (int j = 0; j < copyOldMap.width; ++j)
		{
			copyOldMap.gameMap[i][j] = oldMap.gameMap[i][j];
		}
	}
	return copyOldMap;
}

Map creatingNewMapOnCopy(const Map & copyOldMap, Player &player)
{
	Map newMap;
	newMap.height = copyOldMap.height;
	newMap.width = copyOldMap.width;
	newMap.playerX = player.y;
	newMap.playerY = player.x;
	std::cout << "\n1: (" << newMap.playerX << ':' << newMap.playerY << ")\n";

	bool is_movement_to_wall = false;
	if (copyOldMap.gameMap[newMap.playerX][newMap.playerY] == '#')
	{
		std::cout << "\nНельзя пройти через стены!\n";
		
		newMap.playerX = copyOldMap.playerY;
		newMap.playerY = copyOldMap.playerX;
		std::cout << "\n2: (" << newMap.playerX << ':' << newMap.playerY << ")\n";
		is_movement_to_wall = true;
	}

	newMap.gameMap = new char* [newMap.height];
	for (int i = 0; i < newMap.height; ++i)
	{
		newMap.gameMap[i] = new char[newMap.width];
		for (int j = 0; j < newMap.width; ++j)
		{
			if (copyOldMap.gameMap[i][j] == 'P')
			{
				if (is_movement_to_wall)
				{
					newMap.gameMap[i][j] = 'P';
				}
				else
				{
					newMap.gameMap[i][j] = '.';
				}
			}
			else if (i == newMap.playerX and j == newMap.playerY)
			{
				if (is_movement_to_wall)
				{
					newMap.gameMap[i][j] = '#';
				}
				else
				{
					newMap.gameMap[i][j] = 'P';
				}
			}
			else
			{
				newMap.gameMap[i][j] = copyOldMap.gameMap[i][j];
			}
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
			if (i == map.playerX and j == map.playerY and map.gameMap[i][j] != '#')
			{
				std::cout << 'P';
			}
			else
			{
				std::cout << map.gameMap[i][j];
			}
		}
		std::cout << '\n';
	}
	std::cout << '\n';
}