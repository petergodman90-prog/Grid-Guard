# Grid Guard

### ESP32-Based Electrical Monitoring and Fault Detection System

Grid Guard is an embedded systems project designed to monitor electrical parameters, detect abnormal operating conditions, and identify unexpected power interruptions.

Developed using an ESP32 and simulated with Wokwi, the project explores how embedded systems can contribute to electrical infrastructure monitoring and protection.

## Project Objectives

- Monitor voltage levels.
- Monitor current levels.
- Detect electrical overload conditions.
- Monitor environmental temperature.
- Identify unexpected power interruptions.
- Generate warnings when monitored parameters exceed defined thresholds.

## Technologies and Components

- ESP32 microcontroller
- Arduino C++
- DHT22 temperature and humidity sensor
- Wokwi online simulator
- Simulated analog sensor inputs
- Three potentiometers for simulated voltage, current, and overload inputs

## System Features

- Voltage monitoring
- Current monitoring
- Overload detection
- Temperature monitoring
- Power interruption detection
- Warning and critical threshold detection

 #Simulation Approach

Potentiometers are used as adjustable analog inputs to simulate changing electrical conditions.

This allows the system to be tested under different operating conditions without requiring physical electrical measurement equipment.

The DHT22 provides temperature readings for environmental monitoring.

##Simulation

![Grid Guard Wokwi Simulation](grid-guard-simulation.png)
The system was developed and tested using the Wokwi online simulator.

The simulation uses configurable sensor inputs to represent different electrical conditions and test the system's response.

## Potential Applications

Grid Guard explores monitoring concepts that could be useful in:

- Hospital equipment monitoring
- Electrical distribution systems
- Industrial equipment monitoring
- Smart energy management systems
- 
## Future Improvements

- Physical hardware implementation
- Integration with real voltage and current sensors
- Improved fault detection mechanisms
- Real-time monitoring dashboard
- Remote notifications
- IoT-based monitoring

##Author

**Godman Peter**

Computer Engineering Student

## Disclaimer

Grid Guard is an educational prototype currently developed and tested through simulation. It is not certified for direct connection to mains electricity.
