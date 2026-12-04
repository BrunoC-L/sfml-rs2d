#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <functional>
#include "units.h"
#include "object.h"

class Tile {
protected:
	std::vector<std::unique_ptr<Object>> objects;
public:
	Tile(const Tile&) = delete;
	Tile(Tile&&) = default;
	Tile& operator=(const Tile&) = delete;
	Tile& operator=(Tile&&) = delete;
	Tile(int x, int y, int borders);
	bool canMoveFrom(const Tile& from);
	bool canMove(VTile delta, int bordersTo, int bordersFrom);
	int borders;
	const VTile position;
	bool walkable;
	void addObject(std::unique_ptr<Object> object);
	const std::unique_ptr<Object>& getObject(const std::string& name);
};
