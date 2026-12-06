#pragma once
#include "object.h"
#include "tile.h"
#include "movingPredicate.h"
#include "random.h"
#include "json.h"

class AbstractUserService;
class AbstractPlayerActionService;
class AbstractTaskScheduler;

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
	Resource(std::string&& fileName, JSON&& json, Tile* tile);
	virtual const std::vector<VTile>& getInteractibleTiles() override;
	virtual VTile size() override;
	virtual const std::vector<std::string>& getInteractions() override;
	virtual const std::string& getName() override;
	virtual void setState(int state) override;
};

class Rock : public Resource {
protected:
	virtual void prospect(const std::shared_ptr<User>& user);
	virtual void tick(Interactor i) override;
	std::string prospects[2];
public:
	Rock(std::string&& fileName, JSON&& json, Tile* tile) : Resource(std::move(fileName), std::move(json), tile) {}
	virtual void build() override;
	virtual void interact(const std::shared_ptr<User>& user, int objectState, const std::string& interaction) override;
	virtual void setState(int state) override;
};

class Tree : public Resource {
protected:
	enum States { UP, DOWN };
	virtual void tick(Interactor i) override;
public:
	Tree(std::string&& fileName, JSON&& json, Tile* tile) : Resource(std::move(fileName), std::move(json), tile) {}
	virtual void build() override;
	virtual void interact(const std::shared_ptr<User>& user, int objectState, const std::string& interaction) override;
};
