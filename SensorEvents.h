#pragma once

#include "EventBus.h"
#include <string>

class SensorEvent : public Event {
public:
	SensorEvent(const std::string &id, double val): sensorId(id), value(val) {}
	inline const std::string& getSensorId() const { return sensorId; }
	inline double getValue() const { return value; }
protected:
	std::string sensorId;
	double value;
};

class TemperatureEvent : public SensorEvent {
public:
	TemperatureEvent(const std::string &id, double temp): SensorEvent(id, temp) {}
	std::string getType() const override { return "Temperature"; }
};

class WaterLevelEvent : public SensorEvent {
public:
	WaterLevelEvent(const std::string &id, double level) : SensorEvent(id, level) {}
	std::string getType() const override { return "WaterLevel"; }
};

class HumidityEvent : public SensorEvent {
public:
	HumidityEvent(const std::string &id, double humidity) : SensorEvent(id, humidity) {}
	std::string getType() const override { return "Humidity"; }
};