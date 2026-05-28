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
void EventSystem::SubscribeEventCallbackFunction(std::string const& eventName, EnventCallbackFunction functionPtr, std::string eventDescribe, bool isCommand)
{
	m_subscriptionListsByEventName[eventName].push_back(functionPtr);
	if(!eventDescribe.empty()) {
		m_eventDescribeByEventName[eventName] = eventDescribe;
	}
	else {
		m_eventDescribeByEventName[eventName] = "No description for this event...";
	}

	if (isCommand) {
		m_isRegistedAsCommand[eventName] = true;
	}
	else {
		m_isRegistedAsCommand[eventName] = false;
	}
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
	if(m_subscriptionListsByEventName[eventName].empty()) {
		m_subscriptionListsByEventName.erase(eventName);
		m_eventDescribeByEventName.erase(eventName);
		m_isRegistedAsCommand.erase(eventName);
	}
}

//-----------------------------------------------------------------------------------------------
int EventSystem::FireEvent(std::string const& eventName, EventArgs& args)
{
	if (m_subscriptionListsByEventName.find(eventName) == m_subscriptionListsByEventName.end()) {
		return 0;
	}
	int returnCount = 0;
	for (int i = 0; i < (int)m_subscriptionListsByEventName[eventName].size(); i++) {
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
std::string const& EventSystem::GetEventDescribe(std::string const& eventName)
{
	return m_eventDescribeByEventName[eventName];
}

//-----------------------------------------------------------------------------------------------
bool EventSystem::IsEventRegistedAsCommand(std::string const& eventName)
{
	return m_isRegistedAsCommand[eventName];
}

//-----------------------------------------------------------------------------------------------
int EventSystem::FireEvent(std::string const& eventName)
{
	EventArgs args;
	return FireEvent(eventName, args);
}

//-----------------------------------------------------------------------------------------------
void SubscribeEventCallbackFunction(std::string const& eventName, EnventCallbackFunction functionPtr, std::string eventDescribe, bool isCommand)
{
	if(g_engine!=nullptr && g_engine->m_eventSystem!=nullptr)
	{
		g_engine->m_eventSystem->SubscribeEventCallbackFunction(eventName, functionPtr, eventDescribe, isCommand);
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
