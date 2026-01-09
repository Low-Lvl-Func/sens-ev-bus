#pragma once

#include "EventBus.h"
#include "Sensors.h"

class Display : public Subscriber {
public:
	Display(const std::string& id, EventBus* bus);
	virtual ~Display();

	void subscribeToEventType(const std::string& eventType);
	void onEvent(const Event& event) override;
protected:
	std::string displayId;
	EventBus* eventBus;
	std::vector<std::string> subscribedEventTypes;

	virtual void displayData(const SensorEvent &sensorEvent) = 0;
};

// Numeric display - shows current values
class NumericDisplay : public Display {
public:
    NumericDisplay(const std::string& id, EventBus* bus);

protected:
    void displayData(const SensorEvent& sensorEvent) override;
};

// Max value display - tracks and shows maximum values
class MaxValueDisplay : public Display {
private:
    std::unordered_map<std::string, double> maxValues;

public:
    MaxValueDisplay(const std::string& id, EventBus* bus);

protected:
    void displayData(const SensorEvent& sensorEvent) override;
};

// Text display - shows descriptive text based on values
class TextDisplay : public Display {
public:
    TextDisplay(const std::string& id, EventBus* bus);

protected:
    void displayData(const SensorEvent& sensorEvent) override;

private:
    std::string getTemperatureDescription(double temp);
    std::string getWaterLevelDescription(double level);
    std::string getHumidityDescription(double humidity);
};