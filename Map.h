#pragma once

struct MapTemplate
{
	const char** rawMap;
	int height;
	int width;
};
struct Map
{
	char** gameMap;
	int height;
	int width;
};

Map creatingNewMap(const MapTemplate& currentLevel);
void printMap(const Map& map);
void freeGameMapMemory(Map& map);