#pragma once
#include "abstractService.h"
#include "packets.h"
#include <functional>

class Object;

class AbstractPlayerActionService : public AbstractService {
public:
	virtual VTile getPlayerPosition(const std::shared_ptr<User>& user) = 0;
	virtual void onGameTick() = 0;
	virtual void goToObject(std::shared_ptr<User> user, Object* object, std::function<void()> callback) = 0;
	virtual void subscribeToInteractionInterruption(const std::shared_ptr<User>& user, std::function<void()> callback) = 0;
	virtual void onLogin(const std::shared_ptr<User>& user, VTile position) = 0;
	virtual void onLogout(const std::shared_ptr<User>& user) = 0;
};
