
# Hydroponic Water-Level Monitoring System

A prototype hydroponic water-level monitoring system developed to help small-scale urban farmers in Lusaka, Zambia monitor water availability and identify low water levels before the reservoir runs empty.

The prototype uses an ESP32-based sensor system to monitor reservoir water levels and a Raspberry Pi touchscreen dashboard to display readings. It also provides visual and audible alerts when the water level becomes low.

The system was developed as part of a university project exploring practical technology solutions for urban agriculture.

## Problem Statement

Small-scale urban vegetable farmers in Lusaka struggle to maintain consistent crop production because of unreliable water availability and limited growing space, leading to crop losses and unstable income.

## Project Overview

The broader project explored vertical hydroponic farming as a space-efficient approach to urban food production.

As a practical prototype, we focused on one important part of the system: monitoring the water level in the reservoir and notifying the user when the water level becomes too low.

A water-level sensor provides readings to the microcontroller. The monitoring interface displays the water-level information on a Raspberry Pi touchscreen, while visual and audible alerts help notify the user when the reservoir needs attention.

## System Features

## Features

- Real-time water-level monitoring using a water-level sensor.
- Sensor readings processed by the microcontroller.
- Water-level readings displayed on a Raspberry Pi touchscreen dashboard.
- Visual alerts using an LED when water levels become low.
- Audible alerts using a buzzer.
- Python-based dashboard for displaying sensor readings.
- Different alert behaviour depending on the detected water level.
  
## Technologies and Components

### Software
- Python 
- Arduino IDE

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

1. The water-level sensor measures the amount of water in the reservoir.
2. The microcontroller processes the sensor readings.
3. The readings are sent through serial communication to the Raspberry Pi.
4. The Python dashboard displays the water-level readings on the touchscreen.
5. When the water level drops below predefined thresholds, the system activates the LED and buzzer alerts.

## Limitations

- The system monitors water levels but does not automatically refill the reservoir.
- It does not monitor or regulate pH or nutrient concentration.
- It does not provide automated control of the growing environment.
- The prototype was developed for demonstration purposes and would require further testing and development before practical deployment.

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

