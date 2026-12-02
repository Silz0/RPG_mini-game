#include "Map.h"
#include "Player.h"
#include "Monsters.h"

#include <iostream>
#include <vector>

MapTemplate creatingNewCurrentLevel(const int& what_level_now, const Player &player)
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
		std::cout << "\nОшибка! Неверный уровень карты.\n";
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

Player correctionPlayerPosition(const Player& player, const Map &oldGameMap)
{
	Player verifiedPlayer;
	verifiedPlayer.name = player.name;
	verifiedPlayer.level = player.level;
	verifiedPlayer.experience = player.experience;
	verifiedPlayer.health = player.health;
	verifiedPlayer.max_health = player.max_health;
	verifiedPlayer.attack = player.attack;
	verifiedPlayer.defense = player.defense;
	verifiedPlayer.x = player.x;
	verifiedPlayer.y = player.y;

	if (oldGameMap.gameMap[verifiedPlayer.y][verifiedPlayer.x] == '#')
	{
		verifiedPlayer.x = oldGameMap.playerX;
		verifiedPlayer.y = oldGameMap.playerY;
		return verifiedPlayer;
	}
	
	return verifiedPlayer;
}

Map creatingNewMapOnCopy(const Map & copyOldMap, const Player &player, const Monsters &monsters)
{
	Map newMap;
	newMap.height = copyOldMap.height;
	newMap.width = copyOldMap.width;
	newMap.playerX = player.y;
	newMap.playerY = player.x;

	bool is_movement_to_wall = false;
	if (copyOldMap.gameMap[newMap.playerX][newMap.playerY] == '#')
	{
		std::cout << "\nНельзя пройти через стены!\n";
		
		newMap.playerX = copyOldMap.playerY;
		newMap.playerY = copyOldMap.playerX;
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
				newMap.gameMap[i][j] = is_movement_to_wall ? 'P' : '.';
			}
			else if (i == newMap.playerX and j == newMap.playerY)
			{
				newMap.gameMap[i][j] = is_movement_to_wall ? '#' : 'P';
			}
			else
			{
				newMap.gameMap[i][j] = copyOldMap.gameMap[i][j];

				for (int k = 0; k < monsters.monsters.size(); ++k)
				{
					if ((monsters.monsters[k].y != 0 and monsters.monsters[k].x != 0) and (i == monsters.monsters[k].y and j == monsters.monsters[k].x))
					{
						newMap.gameMap[i][j] = monsters.monsters[k].alive ? 'M' : '.';
					}
				}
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
			std::cout << map.gameMap[i][j];
		}
		std::cout << '\n';
	}
	std::cout << '\n';
}