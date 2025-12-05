#pragma once

#include "Engine/Core/NamedStrings.hpp"

#include <string>
#include <map>
#include <vector>

typedef void(*EventSystemCallbackFunctionPtr)();
typedef std::vector<EventSystemCallbackFunctionPtr> SubscriberList;
typedef NamedStrings EventArgs;
typedef bool (*EventCallbackFunction)(EventArgs& args); // or you may alternatively use the new C++ “using” syntax for type aliasing



struct EventConfig
{
	bool m_isEnabled = true;
};

class EventSystem
{
public:
	EventSystem() = default;
	EventSystem(EventConfig const& config);
	~EventSystem() = default;

	void Startup() {}
	void Shutdown() {}
	void BeginFrame() {}
	void EndFrame() {}

	void SubscribeEventCallbackFunction(std::string const& eventName, void (*callbackFunction)());
	void UnSubscribeEventCallbackFunction(std::string const& eventName, void (*callbackFunction)());
	void FireEvent(std::string const& eventName);
	void FireEvent(std::string const& eventName, EventArgs& args);
public:
	// Both of these are the same
	//std::map<std::string, std::vector<void (*)()> > m_listOfSubscribersByEventName;
	//std::map<std::string, std::vector<EventSystemCallbackFunctionPtr> > m_listOfSubscribersByEventName;
	std::map<std::string, SubscriberList> m_listOfSubscribersByEventName;

protected:
	EventConfig m_config;
};

// Standalone global-namespace helper functions; these foward to "the" event system if it exists
void SubscribeEventCallbackFunction(std::string const& eventName, void (*callbackFunction)());
void UnSubscribeEventCallbackFunction(std::string const& eventName, void (*callbackFunction)());
void FireEvent(std::string const& eventName);
//void FireEvent(std::string const& eventName, EventArgs& args;