#include "Map.h"
#include "Player.h"
#include "Monsters.h"
#include "Inventory.h"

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
		newCurrentLevel = { (const char**)MapLevel_1 , 8, 12 };
		break;

	case 2:
		newCurrentLevel = { (const char**)MapLevel_2 , 10, 14 };
		break;

	case 3:
		newCurrentLevel = { (const char**)MapLevel_3 , 12, 16 };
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
	Player verifiedPlayer = player;

	if (oldGameMap.gameMap[verifiedPlayer.y][verifiedPlayer.x] == '#')
	{
		verifiedPlayer.x = oldGameMap.playerX;
		verifiedPlayer.y = oldGameMap.playerY;
		return verifiedPlayer;
	}
	return verifiedPlayer;
}

Position what_player_on(const Player& player, const MapMonsters& monsters, const MapItems& items, const Map& gameMap )
{
	for (int i = 0; i < monsters.monster.size(); ++i)
	{
		if (player.y == monsters.monster[i].y and player.x == monsters.monster[i].x and monsters.monster[i].alive)
		{
			return Monster;
		}
	}
	for (int i = 0; i < items.item.size(); ++i)
	{
		if (player.y == items.item[i].y and player.x == items.item[i].x and items.item[i].onMap)
		{
			return Item;
		}
	}

	bool player_on_exit = true;
	for (int i = 0; i < gameMap.height; ++i)
	{
		for (int j = 0; j < gameMap.width; ++j)
		{
			if (gameMap.gameMap[i][j] == 'E')
			{
				player_on_exit = false;
				return Error;
			}
		}
	}
	return Exit;

}

MapMonster player_on_monster(const Player& player, const MapMonsters& monsters)
{
	for (int i = 0; i < monsters.monster.size(); ++i)
	{
		if (player.y == monsters.monster[i].y and player.x == monsters.monster[i].x and monsters.monster[i].alive)
		{
			return monsters.monster[i];
		}
	}
}

MapItem player_on_item(const Player& player, const MapItems& items)
{
	for (int i = 0; i < items.item.size(); ++i)
	{
		if (player.y == items.item[i].y and player.x == items.item[i].x and items.item[i].onMap)
		{
			return items.item[i];
		}
	}
}

Map creatingNewMapOnCopy(const Map & copyOldMap, const Player &player, const MapMonsters &monsters)
{
	Map newMap;
	newMap.height = copyOldMap.height;
	newMap.width = copyOldMap.width;
	newMap.playerX = player.y;
	newMap.playerY = player.x;

	bool is_movement_to_wall = false;
	if (copyOldMap.gameMap[newMap.playerX][newMap.playerY] == '#')
	{

		std::cout << "Нельзя пройти через стены!\n\n";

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

				for (int k = 0; k < monsters.monster.size(); ++k)
				{
					if ((monsters.monster[k].y != 0 and monsters.monster[k].x != 0) and (i == monsters.monster[k].y and j == monsters.monster[k].x))
					{
						newMap.gameMap[i][j] = monsters.monster[k].alive ? 'M' : '.';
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