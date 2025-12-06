#pragma once

#include "Engine/Core/NamedStrings.hpp"

#include <string>
#include <map>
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
	
	// TODO FIX IMPLMENTATION
	void SubscribeEventCallbackFunction(std::string const& eventName, EventCallbackFunction callBackFunction);
	void UnSubscribeEventCallbackFunction(std::string const& eventName, EventCallbackFunction callBackFunction);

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

//-----------------------------------------------------------------------------------------------
// Standalone global-namespace helper functions; these foward to "the" event system if it exists


// TODO IMPLEMENT
void SubscribeEventCallbackFunction(std::string const& eventName, EventCallbackFunction callBackFunction);
void UnSubscribeEventCallbackFunction(std::string const& eventName, EventCallbackFunction callBackFunction);

void FireEvent(std::string const& eventName);
void FireEvent(std::string const& eventName, EventArgs& args);

bool MyPersonalSunrise(EventArgs& args);
bool AnotherSunriseThing(EventArgs& args);
bool YetAnotherFunction(EventArgs& args);