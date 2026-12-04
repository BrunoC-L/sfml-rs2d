#pragma once
#include "object.h"
#include "subscribeToInteractionInterruption.h"
#include "abstractPlayerActionService.h"
#include "tile.h"
#include "movingPredicate.h"
#include "random.h"
#include "json.h"
#include "abstractUserService.h"
#include "abstractTaskScheduler.h"

struct ObjectState {
	std::string name;
	std::string examine;
	std::vector<std::string> interactions;
	std::vector<VTile> interactibleTiles;
	VTile size;
	bool calculatedInteractibleTiles;
	JSON textures;
};

struct Interactor {
	std::shared_ptr<User> user;
	int interactionindex;
};

class Resource : public Object {
protected:
	AbstractUserService* userService;
	AbstractPlayerActionService* playerActionService;
	AbstractTaskScheduler* scheduler;
	virtual void collect(const std::shared_ptr<User>& user);
	virtual void examine(const std::shared_ptr<User>& user);
	virtual bool requirementsMet(const std::shared_ptr<User>& user);
	virtual void giveExperience(const std::shared_ptr<User>& user);
	std::vector<ObjectState> states;
	std::vector<Interactor> interactors;
	virtual void onGameTick() override;
	virtual void tick(Interactor) = 0;
	JSON json;
	virtual void updateRepresentation() override;
public:
	Resource(std::string&& fileName, JSON&& json, Tile* tile, AbstractUserService* userService, AbstractPlayerActionService* playerActionService, AbstractObjectService* objectService, AbstractTaskScheduler* scheduler);
	virtual const std::vector<VTile>& getInteractibleTiles() override;
	virtual VTile size() override;
	virtual const std::vector<std::string>& getInteractions() override;
	virtual const std::string& getName() override;
	virtual void setState(int state) override;
};
