#pragma once
#include "abstractService.h"
#include <string>

class Object;

class AbstractObjectService : public AbstractService {
public:
	virtual void interact(const std::shared_ptr<User>& user, VTile v, int objectState, const std::string& interaction, std::string objectName) = 0;
	virtual void onGameTick() = 0;
	virtual void registerObject(Object* object) = 0;
	virtual void notifyObjectChanged(Object* object) = 0;
	virtual void notifyPlayerChunkChange(const std::shared_ptr<User>& user, VChunk newChunk) = 0;
};
