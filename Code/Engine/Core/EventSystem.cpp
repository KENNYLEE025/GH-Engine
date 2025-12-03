#include "Engine/Core/EventSystem.hpp"

EventSystem::EventSystem(EventConfig const& config)
	: m_config(config)
{
	
}

//-----------------------------------------------------------------------------------------------
void EventSystem::SubscribeEventCallbackFunction(std::string const& eventName, void(*callbackFunction)())
{
	m_listOfSubscribersByEventName[eventName].push_back(callbackFunction);
}

//-----------------------------------------------------------------------------------------------
void EventSystem::FireEvent(std::string const& eventName)
{
	SubscriberList& subscribers = m_listOfSubscribersByEventName[eventName];
	for (int i = 0; i < (int)subscribers.size(); i++)
	{
		if (subscribers[i] != nullptr)
		{
			subscribers[i]();
		}
	}
}

