#pragma once

#include <string>
#include <map>
#include <vector>

typedef void(*EventSystemCallbackFunctionPtr)();
typedef std::vector<EventSystemCallbackFunctionPtr> SubscriberList;

class EventSystem
{
public:
	EventSystem(/*EventSystemConfig const& config*/) = default;
	~EventSystem() = default;

	void Startup() {}
	void Shutdown() {}
	void BeginFrame() {}
	void EndFrame() {}

	void SubscribeEventCallbackFunction(std::string const& eventName, void (*callbackFunction)());
	void FireEvent(std::string const& eventName);
public:
	// Both of these are the same
	//std::map<std::string, std::vector<void (*)()> > m_listOfSubscribersByEventName;
	//std::map<std::string, std::vector<EventSystemCallbackFunctionPtr> > m_listOfSubscribersByEventName;
	std::map<std::string, SubscriberList> m_listOfSubscribersByEventName;
};