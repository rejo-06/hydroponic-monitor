# hydroponic-monitor
A smart hydroponic water-level monitoring system integrating an ESP32, Arduino-based sensor programming, a Raspberry Pi touchscreen and a Python dashboard for real-time water-level monitoring and alerts.

# Hydroponic Water-Level Monitoring System

A prototype hydroponic water-level monitoring system developed to help small-scale urban farmers in Lusaka, Zambia monitor water availability and identify low water levels before the reservoir runs empty.

The project combines embedded programming and a Python-based monitoring interface, integrating an ESP32, Arduino code and a Raspberry Pi touchscreen display.

## Problem Statement

Small-scale urban vegetable farmers in Lusaka struggle to maintain consistent crop production because of unreliable water availability and limited growing space, leading to crop losses and unstable income.

## Project Overview

The broader project explored vertical hydroponic farming as a space-efficient approach to urban food production.

As a practical prototype, we focused on one important part of the system: monitoring the water level in the reservoir and notifying the user when the water level becomes too low.

A water-level sensor provides readings to the microcontroller. The monitoring interface displays the water-level information on a Raspberry Pi touchscreen, while visual and audible alerts help notify the user when the reservoir needs attention.

## System Features

- Water-level monitoring using a sensor.
- Detection of changes in the reservoir water level.
- Display of water-level information through a Raspberry Pi touchscreen.
- Low-water warnings when the configured threshold is reached.
- LED and buzzer alerts to notify the user.
- Python-based monitoring interface.

## Technologies and Components

### Software
- Python 3
- Arduino IDE
- C/C++ (Arduino programming)

### Hardware
- ESP32 microcontroller
- Raspberry Pi
- Raspberry Pi touchscreen display
- Water-level sensor
- LED
- Buzzer
- Breadboard and jumper wires
- Water container / reservoir

## How It Works

1. The water-level sensor detects the amount of water in the reservoir.
2. The microcontroller processes the sensor readings.
3. The monitoring application receives and displays the water-level information.
4. When the water level reaches the configured low threshold, the system displays a warning.
5. The LED and buzzer provide additional alerts to notify the user.

## Testing

The prototype was tested by changing the water level and observing how the monitoring system responded.

The tests covered:
- System startup and display of water-level information.
- Sensor readings when the water level changed.
- Detection of low-water conditions.
- Display of low-water warnings.
- Activation of the LED and buzzer alerts.

The documented prototype tests reported successful results for these scenarios.

## Project Scope and Limitations

The implemented prototype focused on water-level monitoring and alerts. It was not a complete automated hydroponic farming system.

The prototype did not implement:
- Automatic reservoir refilling.
- Automated nutrient management.
- pH monitoring and regulation.
- Complete monitoring of all environmental conditions required for plant growth.

Further development would be needed to integrate the monitoring prototype into a complete vertical hydroponic farming system.

## Project Outcome

The project resulted in a functional water-level monitoring prototype demonstrating how embedded systems and a Python-based touchscreen interface can be combined to address a practical water-management challenge in urban farming.

## Contributors

Developed collaboratively by **Rejoice and Hazel** as part of a university project.

