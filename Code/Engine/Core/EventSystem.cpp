#include "Engine/Core/EventSystem.hpp"
#include "Engine/Core/Engine.hpp"

//-----------------------------------------------------------------------------------------------
EventSystem::EventSystem(EventSystemConfig const& config)
	:m_config( config )
{
}

//-----------------------------------------------------------------------------------------------
EventSystem::~EventSystem()
{
}

//-----------------------------------------------------------------------------------------------
void EventSystem::Startup()
{
}

//-----------------------------------------------------------------------------------------------
void EventSystem::Shutdown()
{
}

//-----------------------------------------------------------------------------------------------
void EventSystem::BeginFrame()
{
}

//-----------------------------------------------------------------------------------------------
void EventSystem::EndFrame()
{
}

//-----------------------------------------------------------------------------------------------
void EventSystem::SubscribeEventCallbackFunction(std::string const& eventName, EnventCallbackFunction functionPtr)
{
	m_subscriptionListsByEventName[eventName].push_back(functionPtr);
}

//-----------------------------------------------------------------------------------------------
void EventSystem::UnsubscribeEventCallbackFunction(std::string const& eventName, EnventCallbackFunction functionPtr)
{
	for (auto iter = m_subscriptionListsByEventName[eventName].begin(); iter != m_subscriptionListsByEventName[eventName].end(); iter++) {
		if (*iter == functionPtr) {
			m_subscriptionListsByEventName[eventName].erase(iter);
			break;
		}
	}
}

//-----------------------------------------------------------------------------------------------
int EventSystem::FireEvent(std::string const& eventName, EventArgs& args)
{
	int returnCount = 0;
	for (int i = 0; i < m_subscriptionListsByEventName[eventName].size(); i++) {
		if (m_subscriptionListsByEventName[eventName][i] != nullptr) {
			returnCount++;
			if (m_subscriptionListsByEventName[eventName][i](args)) {
				return returnCount;
			}
		}
	}
	return returnCount;
}

//-----------------------------------------------------------------------------------------------
std::map<std::string, SubscriptionList> const& EventSystem::GetAllEventSubscriptions() const
{
	return m_subscriptionListsByEventName;
}

//-----------------------------------------------------------------------------------------------
int EventSystem::FireEvent(std::string const& eventName)
{
	EventArgs args;
	return FireEvent(eventName, args);
}

//-----------------------------------------------------------------------------------------------
void SubscribeEventCallbackFunction(std::string const& eventName, EnventCallbackFunction functionPtr)
{
	if(g_engine!=nullptr && g_engine->m_eventSystem!=nullptr)
	{
		g_engine->m_eventSystem->SubscribeEventCallbackFunction(eventName, functionPtr);
	}
}

//-----------------------------------------------------------------------------------------------
void UnsubscribeEventCallbackFunction(std::string const& eventName, EnventCallbackFunction functionPtr)
{
	if (g_engine != nullptr && g_engine->m_eventSystem != nullptr)
	{
		g_engine->m_eventSystem->UnsubscribeEventCallbackFunction(eventName, functionPtr);
	}
}

//-----------------------------------------------------------------------------------------------
int FireEvent(std::string const& eventName, EventArgs& args)
{
	if (g_engine != nullptr && g_engine->m_eventSystem != nullptr)
	{
		return g_engine->m_eventSystem->FireEvent(eventName, args);
	}
	return 0;
}

//-----------------------------------------------------------------------------------------------
int FireEvent(std::string const& eventName)
{
	if (g_engine != nullptr && g_engine->m_eventSystem != nullptr)
	{
		return g_engine->m_eventSystem->FireEvent(eventName);
	}
	return 0;
}
