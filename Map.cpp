#include "Map.h"
#include "Player.h"
#include "Monsters.h"
#include "Inventory.h"

#include <iostream>
#include <vector>

MapTemplate creatingNewCurrentLevel(const int& what_level_now, const Player& player, std::string& errors)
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
		errors = "\nОшибка! Неверный уровень карты.\n";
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

Map creatingNewMap(const MapTemplate& currentLevel)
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

Position what_player_on(const Player& player, const MapMonsters& monsters, const MapItems& items, const Map& gameMap)
{
	for (int i = 0; i < monsters.monster.size(); ++i)
	{
		if (player.y == monsters.monster[i].y and player.x == monsters.monster[i].x and monsters.monster[i].alive)
		{
			return Position::Monster;
		}
	}
	for (int i = 0; i < items.item.size(); ++i)
	{
		if (player.y == items.item[i].y and player.x == items.item[i].x and items.item[i].onMap)
		{
			return Position::Item;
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
				return Position::Error;
			}
		}
	}
	return Position::Exit;

}

int player_on_monster(const Player& player, const MapMonsters& monsters)
{
	for (int i = 0; i < monsters.monster.size(); ++i)
	{
		if (player.y == monsters.monster[i].y and player.x == monsters.monster[i].x and monsters.monster[i].alive)
		{
			return i;
		}
	}
	return -1;
}

int player_on_item(const Player& player, const MapItems& items)
{
	for (int i = 0; i < items.item.size(); ++i)
	{
		if (player.y == items.item[i].y and player.x == items.item[i].x and items.item[i].onMap)
		{
			return i;
		}
	}
	return -1;
}

bool checking_inventory_fill(const Inventory& inventory)
{
	for (int i = 0; i < inventory.item.size(); ++i)
	{
		if (inventory.item[i].description == "")
		{
			return false;
		}
	}
	return true;
}

bool verify_all_monsters_killed(const MapMonsters& monsters)
{
	for (int i = 0; i < monsters.monster.size(); ++i)
	{
		if (monsters.monster[i].alive)
		{
			return false;
		}
	}
	return true;
}

Map_Player creatingNewMapOnCopy(const Map& oldGameMap, const Player& player, const MapMonsters& monsters, const MapItems& items, const Inventory& inventory, std::string& errors, const bool& is_movement_key_not_pressed)
{
	Map newMap;
	newMap.height = oldGameMap.height;
	newMap.width = oldGameMap.width;
	newMap.playerX = player.y;
	newMap.playerY = player.x;

	Player newPlayer = player;

	bool is_inventory_full = false;
	bool is_all_monsters_killed = false;

	bool is_movement_to_wall = false;
	bool is_movement_to_exit = false;

	if (oldGameMap.gameMap[newMap.playerX][newMap.playerY] == '#')
	{
		is_movement_to_wall = true;
		errors = "\nНельзя пройти через стены!\n";
		newMap.playerX = oldGameMap.playerY;
		newMap.playerY = oldGameMap.playerX;
	}
	else if (oldGameMap.gameMap[newMap.playerX][newMap.playerY] == 'I')
	{
		is_inventory_full = checking_inventory_fill(inventory);
		if (is_inventory_full)
		{
			errors = "\nНельзя подобрать предмет, инвентарь полон!\n";
			newMap.playerX = oldGameMap.playerY;
			newMap.playerY = oldGameMap.playerX;
		}
	}
	else if (oldGameMap.gameMap[newMap.playerX][newMap.playerY] == 'E')
	{
		is_movement_to_exit = true;
		is_all_monsters_killed = verify_all_monsters_killed(monsters);
		if (!is_all_monsters_killed)
		{
			errors = "\nУбейте всех монстров!\n";
			newMap.playerX = oldGameMap.playerY;
			newMap.playerY = oldGameMap.playerX;
		}
	}

	newMap.gameMap = new char* [newMap.height];
	for (int i = 0; i < newMap.height; ++i)
	{
		newMap.gameMap[i] = new char[newMap.width];
		for (int j = 0; j < newMap.width; ++j)
		{
			if (oldGameMap.gameMap[i][j] == 'P' and !is_movement_key_not_pressed)
			{
				if (is_movement_to_wall or is_inventory_full or (is_movement_to_exit and !is_all_monsters_killed))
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
				newMap.gameMap[i][j] = 'P';

			}
			else
			{
				newMap.gameMap[i][j] = oldGameMap.gameMap[i][j];

				for (int k = 0; k < monsters.monster.size(); ++k)
				{
					if ((monsters.monster[k].y != 0 and monsters.monster[k].x != 0) and (i == monsters.monster[k].y and j == monsters.monster[k].x))
					{
						newMap.gameMap[i][j] = monsters.monster[k].alive ? 'M' : '.';
					}
				}
				for (int k = 0; k < items.item.size(); ++k)
				{
					if ((items.item[k].y != 0 and items.item[k].x != 0) and (i == items.item[k].y and j == items.item[k].x))
					{
						newMap.gameMap[i][j] = items.item[k].onMap ? 'I' : '.';
					}
				}
			}
		}
	}
	if (is_movement_to_wall or is_inventory_full or (is_movement_to_exit and !is_all_monsters_killed))
	{
		newPlayer.x = oldGameMap.playerX;
		newPlayer.y = oldGameMap.playerY;
	}
	return { newMap, newPlayer };
}

void printMap(const Map& map)
{
	for (int i = 0; i < map.height; ++i)
	{
		for (int j = 0; j < map.width; ++j)
		{
			std::cout << map.gameMap[i][j];
		}
		std::cout << '\n';
	}
}