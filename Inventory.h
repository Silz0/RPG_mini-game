#pragma once

#include <vector>
#include <map>
#include <string>

struct MapItem
{
	int x;
	int y;
	bool onMap;
};

struct Item
{
	std::string name;
	std::string description;
	int value;

};

struct MapItems
{
	std::vector<MapItem> item{ 2 };
};

struct Inventory
{
	std::vector<Item> item{ 2 };
};

const std::map<int, Item> ITEMS_TEMPLATES =
{
	{ 1,{ "Малое зелье", "Восстанавливает 40 здоровья", 40 } },
	{ 2,{ "Большое зелье", "Восстанавливает 70 здоровья", 70 } },
	{ 3,{ "Точильный камень", "Навсегда увеличивает атаку на 3", 3 } }
};

MapItems creatingNewItems(const int& what_level_now);