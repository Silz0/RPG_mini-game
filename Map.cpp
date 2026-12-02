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

Position what_player_on(const Player& player, const MapMonsters& monsters, const MapItems& items, const Map& gameMap )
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
}

bool checking_inventory_fill(const Inventory& inventory)
{
	for (int i = 0; i < 2; ++i)
	{
		if (inventory.item[i].description == "")
		{
			return false;
		}
	}
	return true;
}

Map_Player creatingNewMapOnCopy(const Map & oldGameMap, const Player& player, const MapMonsters& monsters, const MapItems& items, const Inventory& inventory, const bool& is_pressed_key_Esc_or_I)
{
	Map newMap;
	newMap.height = oldGameMap.height;
	newMap.width = oldGameMap.width;
	newMap.playerX = player.y;
	newMap.playerY = player.x;

	Player newPlayer = player;

	bool is_inventory_full = false;
	if (oldGameMap.gameMap[newMap.playerX][newMap.playerY] == 'I')
	{
		is_inventory_full = checking_inventory_fill(inventory);
		if (is_inventory_full)
		{
			std::cout << "Нельзя подобрать предмет, инвентарь полон!\n\n";
			newMap.playerX = oldGameMap.playerY;
			newMap.playerY = oldGameMap.playerX;
		}
	}

	bool is_movement_to_wall = false;
	if (oldGameMap.gameMap[newMap.playerX][newMap.playerY] == '#')
	{
		std::cout << "Нельзя пройти через стены!\n\n";
		newMap.playerX = oldGameMap.playerY;
		newMap.playerY = oldGameMap.playerX;
		is_movement_to_wall = true;
	}

	newMap.gameMap = new char* [newMap.height];
	for (int i = 0; i < newMap.height; ++i)
	{
		newMap.gameMap[i] = new char[newMap.width];
		for (int j = 0; j < newMap.width; ++j)
		{
			if (oldGameMap.gameMap[i][j] == 'P' and !is_pressed_key_Esc_or_I)
			{
				if (is_movement_to_wall or is_inventory_full)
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

	if (is_movement_to_wall or is_inventory_full)
	{
		newPlayer.x = oldGameMap.playerX;
		newPlayer.y = oldGameMap.playerY;
	}
	return { newMap, newPlayer };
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