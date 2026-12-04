#include "objectFactory.h"
#include "tile.h"
#include "char_array_crc32.h"
#include "string_crc32.h"
#include "resource.h"
#include "tree.h"
#include "rock.h"
#include "onExit.h"

#define entry(EnumName, fileNameInListFolder) EnumName = char_array_crc32(fileNameInListFolder),

// Object names are reused in various places so we have to prefix them with an underscore to avoid conflicts
enum {
	entry(_Tree, "Tree")
	entry(_Copper_Rock, "Copper Rock")
	entry(_Trees, "tree")
	entry(_Rocks, "rock")
};

std::unique_ptr<Object> ObjectFactory::create(std::string filename, JSON object, Tile* tile, AbstractUserService* userService, AbstractPlayerActionService* playerActionService, AbstractObjectService* objectService, AbstractTaskScheduler* scheduler) {
	std::unique_ptr<Object> obj = _create(std::move(filename), std::move(object), tile, userService, playerActionService, objectService, scheduler);
	obj->build();
	return obj;
}

std::unique_ptr<Object> ObjectFactory::_create(std::string filename, JSON object, Tile* tile, AbstractUserService* userService, AbstractPlayerActionService* playerActionService, AbstractObjectService* objectService, AbstractTaskScheduler* scheduler) {
	if (object.find("type") != object.getProperties().end()) {
		auto type = string_crc32(object.get("type").asString());
		switch (type) {
			case _Trees:
				return std::make_unique<Tree>(std::move(filename), std::move(object), tile, userService, playerActionService, objectService, scheduler);
			case _Rocks:
				return std::make_unique<Rock>(std::move(filename), std::move(object), tile, userService, playerActionService, objectService, scheduler);
		}
	}
	unsigned exactType = string_crc32(filename);
	switch (exactType) {
		case _Tree:
		case _Copper_Rock:
		default:
			throw std::runtime_error("Bad crc32");
	}
}
