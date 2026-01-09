#pragma once

#include <string>
#include <unordered_map>
#include <vector>

class Event {
public:
	virtual ~Event() = default;
	virtual std::string getType() const = 0;
};

class Subscriber {
public:
	virtual ~Subscriber() = default;
	virtual void onEvent(const Event &event) = 0;
};

class EventBus {
public:
	void subscribe(const std::string &eventType, Subscriber *subscriber);
	void unsubscribe(const std::string &eventTyper, Subscriber *subscriber);
	void publish(const Event &event);
private:
	std::unordered_map<std::string, std::vector<Subscriber*>> subscribers;
};

