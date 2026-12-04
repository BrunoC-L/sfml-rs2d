#pragma once
#include "object.h"
#include <memory>
#include <string>
#include "json.h"

class Tile;
class AbstractUserService;
class AbstractPlayerActionService;
class AbstractObjectService;
class AbstractTaskScheduler;

class ObjectFactory {
protected:
	virtual std::unique_ptr<Object> _create(std::string filename, JSON object, Tile* tile, AbstractUserService* userService, AbstractPlayerActionService* playerActionService, AbstractObjectService* objectService, AbstractTaskScheduler* scheduler);
public:
	virtual std::unique_ptr<Object> create(std::string filename, JSON object, Tile* tile, AbstractUserService* userService, AbstractPlayerActionService* playerActionService, AbstractObjectService* objectService, AbstractTaskScheduler* scheduler);
};
