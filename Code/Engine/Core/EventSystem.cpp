#include "Engine/Core/EventSystem.hpp"

#include "Engine/Core/Engine.hpp"

//-----------------------------------------------------------------------------------------------
EventSystem::EventSystem(EventConfig const& config)
	: m_config(config)
{
}

//-----------------------------------------------------------------------------------------------
void EventSystem::SubscribeEventCallbackFunction(std::string const& eventName, EventCallbackFunction callBackFunction)
{
	m_listOfSubscribersByEventName[eventName].push_back(callBackFunction);
}

//-----------------------------------------------------------------------------------------------
void EventSystem::UnSubscribeEventCallbackFunction(std::string const& eventName, EventCallbackFunction callBackFunction)
{
	auto found = m_listOfSubscribersByEventName.find(eventName);
	if (found == m_listOfSubscribersByEventName.end())
	{
		return;
	}

	SubscriberList& subscribers = found->second;
	subscribers.erase(std::remove(subscribers.begin(), subscribers.end(), callBackFunction), subscribers.end());
}

//-----------------------------------------------------------------------------------------------
void EventSystem::FireEvent(std::string const& eventName)
{
	EventArgs args;
	FireEvent(eventName, args);
}

//-----------------------------------------------------------------------------------------------
void EventSystem::FireEvent(std::string const& eventName, EventArgs& args)
{
	auto event = m_listOfSubscribersByEventName.find(eventName);
	if (event == m_listOfSubscribersByEventName.end() || event->second.empty())
	{
		if (g_engine && g_engine->m_console)
		{
			g_engine->m_console->AddLine(Stringf("Unknown command: %s", eventName.c_str()), g_engine->m_console->COLOR_ERROR);
		}
		return;
	}

	SubscriberList& subscribers = m_listOfSubscribersByEventName[eventName];
	for (int i = 0; i < (int)subscribers.size(); i++)
	{
		if (subscribers[i] != nullptr)
		{
			bool wasConsumed = subscribers[i](args);
			if (wasConsumed)
			{
				break;		// Do not call any other callbacks; event was consumed by this recipient
			}
		}
	}
}

//-----------------------------------------------------------------------------------------------
std::vector<std::string> EventSystem::GetRegisteredEvents() const
{
	std::vector<std::string> eventNames;
	eventNames.reserve((int)m_listOfSubscribersByEventName.size());
	for (auto const& pair : m_listOfSubscribersByEventName)
	{
		if (!pair.second.empty())
		{
			eventNames.push_back(pair.first);
		}
	}

	return eventNames;
}

//-----------------------------------------------------------------------------------------------
void SubscribeEventCallbackFunction(std::string const& eventName, EventCallbackFunction callBackFunction)
{
	if (g_engine && g_engine->m_events)
	{
		g_engine->m_events->SubscribeEventCallbackFunction(eventName, callBackFunction);
	}
}

//-----------------------------------------------------------------------------------------------
void UnSubscribeEventCallbackFunction(std::string const& eventName, EventCallbackFunction callBackFunction)
{
	if (g_engine && g_engine->m_events)
	{
		g_engine->m_events->UnSubscribeEventCallbackFunction(eventName, callBackFunction);
	}
}

//-----------------------------------------------------------------------------------------------
void FireEvent(std::string const& eventName)
{
	if (g_engine && g_engine->m_events)
	{
		g_engine->m_events->FireEvent(eventName);
	}
}

//-----------------------------------------------------------------------------------------------
void FireEvent(std::string const& eventName, EventArgs& args)
{
	if (g_engine && g_engine->m_events)
	{
		g_engine->m_events->FireEvent(eventName, args);
	}
}

// TODO The following functions are used to test Assignment 8, ensuring that the functionality of function pointers work
//-----------------------------------------------------------------------------------------------
bool MyPersonalSunrise([[maybe_unused]] EventArgs& args)
{
	printf("My personal sunrise was called\n");
	return false;
}

//-----------------------------------------------------------------------------------------------
bool AnotherSunriseThing([[maybe_unused]] EventArgs& args)
{
	printf("Another sunrise thing was called\n");
	return false;
}

//-----------------------------------------------------------------------------------------------
bool YetAnotherFunction([[maybe_unused]] EventArgs& args)
{
	printf("Yet another function was called\n");
	return false;
}