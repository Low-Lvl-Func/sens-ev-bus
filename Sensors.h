#pragma once

#include "EventBus.h"
#include "SensorEvents.h"
#include <string>
#include <random>
#include <thread>
#include <chrono>

class Sensor {
public:
	Sensor(const std::string& id, EventBus* bus);
	virtual ~Sensor();

	virtual void startSensing() = 0;
	virtual void stopSensing();
protected:
	std::string sensorId;
	EventBus* eventBus;
	std::mt19937 generator;
	std::uniform_real_distribution<double> distribution;
	bool running;

	virtual void generateAndPublishData() = 0;
	double generateRandomValue();
};

class TemperatureSensor : public Sensor {
public:
    TemperatureSensor(const std::string& id, EventBus* bus);
    void startSensing() override;

protected:
    void generateAndPublishData() override;
};

class WaterLevelSensor : public Sensor {
public:
    WaterLevelSensor(const std::string& id, EventBus* bus);
    void startSensing() override;

protected:
    void generateAndPublishData() override;
};

class HumiditySensor : public Sensor {
public:
    HumiditySensor(const std::string& id, EventBus* bus);
    void startSensing() override;

protected:
    void generateAndPublishData() override;
};