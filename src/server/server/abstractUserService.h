#pragma once
#include <vector>
#include <functional>
#include "abstractService.h"
#include "user.h"
#include <memory>

class AbstractUserService : public AbstractService {
public:
	AbstractUserService() { }
	virtual const std::shared_ptr<User>& getUserByIndex(int index) = 0;
	virtual const std::vector<std::shared_ptr<User>>& getAllUsers() = 0;
	virtual void sendGameMessage(const std::shared_ptr<User>& user, const std::string& message) = 0;
	virtual void onLogout(const std::shared_ptr<User>& user) = 0;
};
