#pragma once
#include "Engine/Core/NamedStrings.hpp"
#include <vector>
#include <string>

//-----------------------------------------------------------------------------------------------
typedef NamedStrings EventArgs;
typedef bool(*EnventSubscription)(EventArgs& args);
typedef std::vector<EnventSubscription> SubscriptionList;
typedef bool(*EnventCallbackFunction)(EventArgs& args);

struct EventSystemConfig {
	bool m_isEnabled = true;
};

//-----------------------------------------------------------------------------------------------
class EventSystem {
public:
	EventSystem(EventSystemConfig const& config);
	~EventSystem();
	void Startup();
	void Shutdown();
	void BeginFrame();
	void EndFrame();

	void SubscribeEventCallbackFunction(std::string const& eventName, EnventCallbackFunction functionPtr);
	void UnsubscribeEventCallbackFunction(std::string const& eventName, EnventCallbackFunction functionPtr);
	int FireEvent(std::string const& eventName, EventArgs& args);
	int FireEvent(std::string const& eventName);
	std::map<std::string, SubscriptionList> const& GetAllEventSubscriptions() const;

protected:
	EventSystemConfig                       m_config;
	std::map<std::string, SubscriptionList> m_subscriptionListsByEventName;
};

void SubscribeEventCallbackFunction(std::string const& eventName, EnventCallbackFunction functionPtr);
void UnsubscribeEventCallbackFunction(std::string const& eventName, EnventCallbackFunction functionPtr);
int FireEvent(std::string const& eventName, EventArgs& args);
int FireEvent(std::string const& eventName);