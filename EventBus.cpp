#include "EventBus.h"
#include <algorithm>

void EventBus::subscribe(const std::string& eventType, Subscriber* subscriber) {
	subscribers[eventType].push_back(subscriber);
}

void EventBus::unsubscribe(const std::string& eventType, Subscriber* subscriber) {
	auto& subs = subscribers[eventType];
	subs.erase(std::remove(subs.begin(), subs.end(), subscriber), subs.end());
}

void EventBus::publish(const Event& event) {
	const std::string eventType = event.getType();
	if (subscribers.find(eventType) != subscribers.cend()) {
		for (Subscriber* sub : subscribers[eventType]) {
			sub->onEvent(event);
		}
	}
}