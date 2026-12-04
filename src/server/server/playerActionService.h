#pragma once
#include "service.h"
#include "abstractPlayerActionService.h"
#include <vector>
#include "units.h"
#include "loginEvent.h"
#include "logoutEvent.h"
#include "constants.h"
#include "playerMoveEvent.h"
#include "subscribeToInteractionInterruption.h"

struct PathPosition {
	std::vector<VTile> path;
	VTile position;
};

class PlayerActionService : public AbstractPlayerActionService, public Service {
	PathPosition pathPositions[MAX_PLAYERS_ONLINE];
	VTile oldPositions[MAX_PLAYERS_ONLINE];
	std::function<void()> movementCompleteCallbacks[MAX_PLAYERS_ONLINE];
	std::function<void()> interactionInterruptionCallbacks[MAX_PLAYERS_ONLINE];
	std::vector<std::pair<std::shared_ptr<User>, VTile>> positions[29][25];
	std::vector<std::vector<std::vector<std::shared_ptr<User>>>> usersByChunk;

	LoginEvent::Observer loginObserver;
	LogoutEvent::Observer logoutObserver;
	SubscribeToInteractionInterruptionEvent::Observer interruptionSubscriptionObserver;

	void updatePlayerPositions();
	void sendPlayerPositions();
	void sendGameTick();
	void checkForTileAndChunkChanges();
	void walk(std::shared_ptr<User> user, std::vector<VTile> destination);
	void walk(std::shared_ptr<User> user, WalkPacket& packet);
public:
	PlayerActionService(ServiceProvider* provider);
	virtual void init() override;
	virtual VTile getPlayerPosition(const std::shared_ptr<User>& user) override;
	virtual void onGameTick() override;
	virtual void goToObject(std::shared_ptr<User> user, Object* object, std::function<void()> callback) override;
};
