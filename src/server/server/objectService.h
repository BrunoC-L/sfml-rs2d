#pragma once
#include "constants.h"
#include "service.h"
#include "abstractObjectService.h"
#include "playerChunkChangeEvent.h"
#include "loginEvent.h"

class ObjectService : public AbstractObjectService, public Service {
	virtual void statePlayerChunk(const PlayerChunkChangeEvent::Data& ev);
	virtual void sendUpdates(const std::shared_ptr<User>& user, VChunk chunk);
	virtual void sendChunkState(const std::shared_ptr<User>& user, VChunk chunk);
	std::vector<Object*> objects_by_chunk[29][25];
	std::vector<Object*> changes_by_chunk[29][25];

	PlayerChunkChangeEvent::Observer positionChangeObserver;
	LoginEvent::Observer loginObserver;
public:
	ObjectService(ServiceProvider* provider);
	virtual void init() override;
	virtual void interact(const std::shared_ptr<User>& user, VTile v, int objectState, const std::string& interaction, std::string objectName) override;
	virtual void onGameTick() override;
	virtual void registerObject(Object* object) override;
	virtual void notifyObjectChanged(Object* object) override;
};
