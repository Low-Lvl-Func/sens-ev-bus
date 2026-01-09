#include "Sensors.h"
#include <thread>

Sensor::Sensor(const std::string &id, EventBus *bus):
	sensorId(id), eventBus(bus), generator(std::random_device{}()),
	distribution(0., 100.), running(false) { }

Sensor::~Sensor() {
	stopSensing();
}

void Sensor::stopSensing() {
	running = false;
}

double Sensor::generateRandomValue() {
	return distribution(generator);
}

//temp sensor
TemperatureSensor::TemperatureSensor(const std::string& id, EventBus* bus) :
	Sensor(id, bus) {
	distribution = std::uniform_real_distribution<double>(-10., 40.);
}

void TemperatureSensor::startSensing() {
	running = true;
	const auto thFunc = [this]()->void {
		while (running) {
			generateAndPublishData();
			std::this_thread::sleep_for(std::chrono::seconds(2));
		}
	};
	std::thread(thFunc).detach();
}

void TemperatureSensor::generateAndPublishData() {
	double temp = generateRandomValue();
	TemperatureEvent event(sensorId, temp);
	eventBus->publish(event);
}

// Water Level Sensor implementation
WaterLevelSensor::WaterLevelSensor(const std::string& id, EventBus* bus)
    : Sensor(id, bus) {
    distribution = std::uniform_real_distribution<double>(0.0, 100.0);
}

void WaterLevelSensor::startSensing() {
    running = true;
    std::thread([this]() {
        while (running) {
            generateAndPublishData();
            std::this_thread::sleep_for(std::chrono::seconds(3));
        }
        }).detach();
}

void WaterLevelSensor::generateAndPublishData() {
    double waterLevel = generateRandomValue();
    WaterLevelEvent event(sensorId, waterLevel);
    eventBus->publish(event);
}

// Humidity Sensor implementation
HumiditySensor::HumiditySensor(const std::string& id, EventBus* bus)
    : Sensor(id, bus) {
    distribution = std::uniform_real_distribution<double>(20.0, 80.0);
}

void HumiditySensor::startSensing() {
    running = true;
    std::thread([this]() {
        while (running) {
            generateAndPublishData();
            std::this_thread::sleep_for(std::chrono::seconds(2));
        }
        }).detach();
}

void HumiditySensor::generateAndPublishData() {
    double humidity = generateRandomValue();
    HumidityEvent event(sensorId, humidity);
    eventBus->publish(event);
}