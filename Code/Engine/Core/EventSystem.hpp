#pragma once

#include "Engine/Core/NamedStrings.hpp"

#include <map>
#include <string>
#include <vector>

//-----------------------------------------------------------------------------------------------
typedef void(*EventSystemCallbackFunctionPtr)();
typedef NamedStrings EventArgs;
typedef bool (*EventCallbackFunction)(EventArgs& args); // or you may alternatively use the new C++ “using” syntax for type aliasing
typedef std::vector<EventCallbackFunction> SubscriberList;

//-----------------------------------------------------------------------------------------------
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
	
	void SubscribeEventCallbackFunction(std::string const& eventName, EventCallbackFunction callBackFunction);
	void UnSubscribeEventCallbackFunction(std::string const& eventName, EventCallbackFunction callBackFunction);

	void FireEvent(std::string const& eventName);
	void FireEvent(std::string const& eventName, EventArgs& args);

	std::vector<std::string> GetRegisteredEvents() const;

public:
	
	std::map<std::string, SubscriberList> m_listOfSubscribersByEventName;

protected:
	EventConfig m_config;
};

//-----------------------------------------------------------------------------------------------
// Standalone global-namespace helper functions; these foward to "the" event system if it exists
void SubscribeEventCallbackFunction(std::string const& eventName, EventCallbackFunction callBackFunction);
void UnSubscribeEventCallbackFunction(std::string const& eventName, EventCallbackFunction callBackFunction);

void FireEvent(std::string const& eventName);
void FireEvent(std::string const& eventName, EventArgs& args);

bool MyPersonalSunrise(EventArgs& args);
bool AnotherSunriseThing(EventArgs& args);
bool YetAnotherFunction(EventArgs& args);