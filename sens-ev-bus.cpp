#include "EventBus.h"
#include "Sensors.h"
#include "Displays.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <memory>


int main() {
    EventBus eventBus;

    // Create sensors
    auto tempTimisoara = std::make_unique<TemperatureSensor>("TemperatureSensorTimisoara", &eventBus);
    auto tempArad = std::make_unique<TemperatureSensor>("TemperatureSensorArad", &eventBus);
    auto waterBucharest = std::make_unique<WaterLevelSensor>("WaterLevelSensorBucharest", &eventBus);
    auto humidityCluj = std::make_unique<HumiditySensor>("HumiditySensorCluj", &eventBus);

    // Create displays
    auto numericDisplay1 = std::make_unique<NumericDisplay>("NumericDisplay1", &eventBus);
    auto numericDisplay2 = std::make_unique<NumericDisplay>("NumericDisplay2", &eventBus);
    auto maxDisplay = std::make_unique<MaxValueDisplay>("MaxValueDisplay", &eventBus);
    auto textDisplay = std::make_unique<TextDisplay>("TextDisplay", &eventBus);

    // Configure display subscriptions
    // NumericDisplay1 subscribes to Temperature and WaterLevel
    numericDisplay1->subscribeToEventType("Temperature");
    numericDisplay1->subscribeToEventType("WaterLevel");

    // NumericDisplay2 subscribes to all sensor types
    numericDisplay2->subscribeToEventType("Temperature");
    numericDisplay2->subscribeToEventType("WaterLevel");
    numericDisplay2->subscribeToEventType("Humidity");

    // MaxDisplay tracks maximum values for all sensor types
    maxDisplay->subscribeToEventType("Temperature");
    maxDisplay->subscribeToEventType("WaterLevel");
    maxDisplay->subscribeToEventType("Humidity");

    // TextDisplay provides descriptive output for Temperature only
    textDisplay->subscribeToEventType("Temperature");
    textDisplay->subscribeToEventType("WaterLevel");

    std::cout << "Starting sensor monitoring system..." << std::endl;
    std::cout << "========================================" << std::endl;

    // Start all sensors
    tempTimisoara->startSensing();
    tempArad->startSensing();
    waterBucharest->startSensing();
    humidityCluj->startSensing();

    // Let the system run for 15 seconds
    std::this_thread::sleep_for(std::chrono::seconds(15));

    std::cout << "\n========================================" << std::endl;
    std::cout << "Stopping sensor monitoring system..." << std::endl;

    // Sensors will be automatically stopped when destructors are called
    return 0;
}
