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
