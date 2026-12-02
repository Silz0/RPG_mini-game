#include "Player.h"

#include <iostream>
#include <string>

Player create_player()
{
	std::string name;
	std::cout << "\nВведите имя персонажа: ";
	getline(std::cin, name);
	return { name, 1, 0, 100, 100, 12, 3, 1, 1 };
}