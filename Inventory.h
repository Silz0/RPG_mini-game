#pragma once
#include "Player.h"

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
	std::string valueType;

};

struct MapItems
{
	std::vector<MapItem> item{ 2 };
};

struct Inventory
{
	std::vector<Item> item{ 2 };
};

struct MapItem_Item
{
	MapItem itemOnMap;
	Item item;
};

struct Inventory_Player_and_usedItem
{
	Inventory inventory;
	Player player;
	Item usedItem;
};

const std::map<int, Item> ITEMS_TEMPLATES =
{
	{ 1,{ "Малое зелье", "Восстанавливает 40 здоровья", 40, "Хп" } },
	{ 2,{ "Большое зелье", "Восстанавливает 70 здоровья", 70, "Хп" } },
	{ 3,{ "Точильный камень", "Навсегда увеличивает атаку на 3", 3, "Урон" } }
};

MapItems creatingNewItems(const int& what_level_now);

MapItem_Item addingItemToInventory(const MapItem& item, const int& what_level_now);

Inventory positionItemCorrection(const Inventory& inventory);

Inventory_Player_and_usedItem inventoryInterface(const Inventory& inventory, const Player& player, std::string& errors);