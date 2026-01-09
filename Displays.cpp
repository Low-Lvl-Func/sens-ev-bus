#include "Displays.h"
#include <iostream>
#include <iomanip>

Display::Display(const std::string &id, EventBus *bus):
	displayId(id), eventBus(bus) { }

Display::~Display() {
	for (const auto& eventType : subscribedEventTypes) {
		eventBus->unsubscribe(eventType, this);
	}
}

void Display::subscribeToEventType(const std::string& eventType) {
	eventBus->subscribe(eventType, this);
	subscribedEventTypes.push_back(eventType);
}

void Display::onEvent(const Event& event) {
	const auto sensorEvent = dynamic_cast<const SensorEvent*>(&event);
	if (sensorEvent != nullptr) {
		displayData(*sensorEvent);
	}
}

// Numeric Display implementation
NumericDisplay::NumericDisplay(const std::string &id, EventBus *bus): 
	Display(id, bus) { }

void NumericDisplay::displayData(const SensorEvent& sensorEvent) {
	std::cout << "[" << displayId << "] "
		<< sensorEvent.getType() << " from " << sensorEvent.getSensorId()
		<< ": " << std::fixed << std::setprecision(2) << sensorEvent.getValue();

	if (sensorEvent.getType() == "Temperature") {
		std::cout << "°C";
	}
	else if (sensorEvent.getType() == "WaterLevel") {
		std::cout << "%";
	}
	else if (sensorEvent.getType() == "Humidity") {
		std::cout << "%";
	}

	std::cout << std::endl;
}

// Max Value Display implementation
MaxValueDisplay::MaxValueDisplay(const std::string& id, EventBus* bus):
	Display(id, bus) { }

void MaxValueDisplay::displayData(const SensorEvent& sensorEvent) {
	const auto key = sensorEvent.getType() + '_' + sensorEvent.getSensorId();
	double currValue = sensorEvent.getValue();

	if (maxValues.find(key) == maxValues.cend() || currValue > maxValues[key]) {
		maxValues[key] = currValue;
		std::cout << "[" << displayId << "] NEW MAX "
			<< sensorEvent.getType() << " from " << sensorEvent.getSensorId()
			<< ": " << std::fixed << std::setprecision(2) << currValue;

		if (sensorEvent.getType() == "Temperature") {
			std::cout << "°C";
		}
		else if (sensorEvent.getType() == "WaterLevel") {
			std::cout << "%";
		}
		else if (sensorEvent.getType() == "Humidity") {
			std::cout << "%";
		}

		std::cout << std::endl;
	}
}

// Text Display implementation
TextDisplay::TextDisplay(const std::string& id, EventBus* bus)
	: Display(id, bus) { }

void TextDisplay::displayData(const SensorEvent& sensorEvent) {
	std::string description;

	if (sensorEvent.getType() == "Temperature") {
		description = getTemperatureDescription(sensorEvent.getValue());
	}
	else if (sensorEvent.getType() == "WaterLevel") {
		description = getWaterLevelDescription(sensorEvent.getValue());
	}
	else if (sensorEvent.getType() == "Humidity") {
		description = getHumidityDescription(sensorEvent.getValue());
	}

	std::cout << "[" << displayId << "] " << sensorEvent.getSensorId()
		<< " reports: " << description << std::endl;
}

std::string TextDisplay::getTemperatureDescription(double temp) {
	if (temp < 0) return "Freezing cold";
	else if (temp < 10) return "Very cold";
	else if (temp < 20) return "Cool";
	else if (temp < 25) return "Comfortable";
	else if (temp < 30) return "Warm";
	else return "Hot";
}

std::string TextDisplay::getWaterLevelDescription(double level) {
	if (level < 20) return "Very low water level - CRITICAL";
	else if (level < 40) return "Low water level";
	else if (level < 70) return "Normal water level";
	else if (level < 90) return "High water level";
	else return "Very high water level - WARNING";
}

std::string TextDisplay::getHumidityDescription(double humidity) {
	if (humidity < 30) return "Very dry air";
	else if (humidity < 40) return "Dry air";
	else if (humidity < 60) return "Comfortable humidity";
	else if (humidity < 70) return "Humid air";
	else return "Very humid air";
}