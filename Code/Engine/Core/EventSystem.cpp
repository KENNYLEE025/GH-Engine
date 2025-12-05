#include "Engine/Core/EventSystem.hpp"

//extern EventSystem* g_eventSystem;

//-----------------------------------------------------------------------------------------------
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
void EventSystem::UnSubscribeEventCallbackFunction(std::string const& eventName, void(*callbackFunction)())
{
	auto found = m_listOfSubscribersByEventName.find(eventName);
	if (found == m_listOfSubscribersByEventName.end()) 
	{
		return;
	}

	std::vector<void(*)()>& subscribers = found->second;
	subscribers.erase( std::remove(subscribers.begin(), subscribers.end(), callbackFunction), subscribers.end());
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

void EventSystem::FireEvent(std::string const& eventName, EventArgs& args)
{
	args;
	SubscriberList& subscribers = m_listOfSubscribersByEventName[eventName];
	for (int i = 0; i < (int)subscribers.size(); i++)
	{
		if (subscribers[i] != nullptr)
		{
			subscribers[i]();
		}
	}
}

//-----------------------------------------------------------------------------------------------
//void SubscribeEventCallbackFunction(std::string const& eventName, void(*callbackFunction)())
//{
//	if (g_eventSystem)
//	{
//		g_eventSystem->SubscribeEventCallbackFunction(eventName, callbackFunction);
//	}
//}
//
////-----------------------------------------------------------------------------------------------
//void UnSubscribeEventCallbackFunction(std::string const& eventName, void(*callbackFunction)())
//{
//	if (g_eventSystem)
//	{ 
//		UnSubscribeEventCallbackFunction(eventName, callbackFunction);
//	}
//}
//
////-----------------------------------------------------------------------------------------------
//void FireEvent(std::string const& eventName)
//{
//	if (g_eventSystem)
//	{
//		FireEvent(eventName);
//	}
//}