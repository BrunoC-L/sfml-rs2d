#include "resource.h"
#include "serviceProvider.h"
#include "services.h"
#include "abstractUserService.h"
#include "abstractPlayerActionService.h"
#include "abstractTaskScheduler.h"

Resource::Resource(std::string&& fileName, JSON&& json, Tile* tile) : Object(fileName, tile), json(json) {
	userService = (AbstractUserService*)ServiceProvider::instance->get(USER);
	playerActionService = (AbstractPlayerActionService*)ServiceProvider::instance->get(PLAYERACTION);
	scheduler = (AbstractTaskScheduler*)ServiceProvider::instance->get(SCHEDULER);
}

void Resource::collect(const std::shared_ptr<User>& user) {
	if (state != 0)
		return;
	playerActionService->goToObject(user, this, [user, this]() {
		interactors.push_back({ user, 0 });
	});
	playerActionService->subscribeToInteractionInterruption(user, [&]() {
		/*auto it = std::find(interactors.begin(), interactors.end(), [&](const Interactor& i) { return i.user == user; });
		if (it != interactors.end())
			interactors.erase(it);*/
	});
}

void Resource::updateRepresentation() {
	Object::updateRepresentation();
	repr["textures"] = states.at(state).textures;
}

void Resource::examine(const std::shared_ptr<User>& user) {
	auto& object = states[state];
	userService->sendGameMessage(user, object.examine);
}

bool Resource::requirementsMet(const std::shared_ptr<User>& user) {
	return true;
}

void Resource::giveExperience(const std::shared_ptr<User>& user) {
}

const std::vector<VTile>& Resource::getInteractibleTiles() {
	auto& objectState = states[state];
	if (!objectState.calculatedInteractibleTiles) {
		objectState.calculatedInteractibleTiles = true;
		std::vector<VTile> occupied = {};
		const auto size = this->size();
		for (int x = 0; x < size.x; ++x)
			for (int y = 0; y < size.y; ++y)
				occupied.push_back(getTile()->position + VTile(x, y));
		objectState.interactibleTiles = MovingPredicate::getNextTo(occupied);
	}
	return objectState.interactibleTiles;
}

VTile Resource::size() {
	auto& objectState = states[state];
	return objectState.size;
}

const std::vector<std::string>& Resource::getInteractions() {
	auto& objectState = states[state];
	return objectState.interactions;
}

const std::string& Resource::getName() {
	return states[state].name;
}

void Resource::setState(int state) {
	interactors = {};
	Object::setState(state);
}

void Resource::onGameTick() {
	for (auto& i : interactors)
		tick(i);
}

void Rock::build() {
	states.reserve(2);
	int size = json.get("size").asInt();
	int requirement = json.get("level requirement").asInt();
	int lives = json.get("lives").asInt();
	std::vector<std::string> interactions[2] = { { "Mine", "Prospect" }, { "Prospect" } };
	prospects[0] = json.get("prospects").getChildren()[0].asString();
	prospects[1] = json.get("prospects").getChildren()[1].asString();
	for (int i : {0, 1}) {
		ObjectState state;
		state.name = "Rock";
		state.examine = "A rock.";
		state.size = VTile(size, size);
		state.interactions = std::move(interactions[i]);
		state.calculatedInteractibleTiles = false;
		state.textures = json.get("textures").get(i);
		states.emplace_back(state);
	}
}

void Rock::interact(const std::shared_ptr<User>& user, int objectState, const std::string& interaction) {
	auto& object = states[state];
	if (state != objectState)
		return;

	if (interaction == "Examine")
		return examine(user);

	if (state == 0 && interaction == "Mine")
		collect(user);

	if (interaction == "Prospect")
		prospect(user);
}

void Rock::prospect(const std::shared_ptr<User>& user) {
	playerActionService->goToObject(user, this, [user, this]() {
		interactors.push_back({ user, 1 });
		});
	playerActionService->subscribeToInteractionInterruption(user, [&]() {
		auto it = std::find_if(interactors.begin(), interactors.end(), [&](const Interactor& i) { return i.user == user; });
		if (it != interactors.end())
			interactors.erase(it);
		});
}

void Rock::tick(Interactor i) {
	if (i.interactionindex == 0) {
		if (state == 1)
			return;
		if (rollPercent(30)) {
			setState(1);
			scheduler->callInTicks(randint(4, 6), [&]() { setState(0); });
		}
	}
	else {
		userService->sendGameMessage(i.user, prospects[state]);
		auto it = std::find_if(interactors.begin(), interactors.end(), [&](const Interactor& j) { return i.user == j.user; });
		if (it != interactors.end())
			interactors.erase(it);
	}
}

void Rock::setState(int state) {
	interactors = {};
	Object::setState(state);
}

void Tree::build() {
	states.reserve(2);
	int size = json.get("size").asInt();
	int requirement = json.get("level requirement").asInt();
	int lives = json.get("lives").asInt();
	std::vector<std::string> interactions[2] = { {"Chop"}, {} };
	for (int i : {0, 1}) {
		ObjectState state;
		state.name = json.get("names").getChildren()[i].asString();
		state.examine = json.get("examines").getChildren()[i].asString();
		state.size = VTile(size, size);
		state.interactions = std::move(interactions[i]);
		state.calculatedInteractibleTiles = false;
		state.textures = json.get("textures").get(i);
		states.emplace_back(state);
	}
}

void Tree::interact(const std::shared_ptr<User>& user, int objectState, const std::string& interaction) {
	auto& object = states[state];
	if (state != objectState)
		return;

	if (interaction == "Examine")
		examine(user);
	else if (state == States::UP && interaction == "Chop")
		collect(user);
}

void Tree::tick(Interactor i) {
	if (state == States::UP && rollPercent(30)) { // 30% chance to cut the tree
		setState(States::DOWN);
		scheduler->callInTicks(randint(4, 6), [&]() { setState(0); });
	}
}
