Smart Vaccine Guard 

ESP32-Based Temperature Monitoring and Alert System for Vaccine Storage

 Project Overview

Smart Vaccine Guard is an embedded systems project designed to monitor temperature conditions in vaccine storage and transportation environments.

The system uses an ESP32 microcontroller to process temperature readings and provide real-time temperature information through an OLED display. It also uses visual and audio alerts to notify users whenever the temperature moves outside the predefined safe range of 2°C–8°C.

The primary objective is to develop a simple, affordable, and adaptable temperature-monitoring solution for temperature-sensitive medical products.

 Problem Statement

Temperature-sensitive vaccines require appropriate storage conditions to maintain their quality and effectiveness.

During storage and transportation, unexpected temperature variations may occur. Without continuous monitoring and timely alerts, these variations may go unnoticed.

This project addresses the need for an accessible temperature-monitoring and alert system.

 Proposed Solution

Smart Vaccine Guard provides:

- Continuous temperature monitoring.
- Real-time temperature display using an OLED screen.
- Green LED indication for normal temperature conditions.
- Red LED indication for abnormal temperature conditions.
- Audible alerts through a buzzer.
- Automatic comparison of temperature readings against predefined limits.

 Hardware Components

Component| Function
ESP32| Main microcontroller
Temperature sensor (DS18B20)| Measures temperature
OLED Display| Displays temperature and warning messages
Green LED| Indicates normal conditions
Red LED| Indicates abnormal conditions
Buzzer| Provides audible alerts
Jumper wires| Establish electrical connections

 Working Principle

1. The temperature sensor measures the temperature inside the storage environment.
2. ESP32 receives and processes the temperature readings.
3. The current temperature is displayed on the OLED screen.
4. The system compares the reading with the configured temperature range of 2°C–8°C.
5. When the temperature is within the specified range, the green LED indicates normal conditions.
6. When the temperature goes below 2°C or above 8°C, the red LED and buzzer provide alerts.

 Software and Technologies

- Arduino IDE
- Embedded C/C++ (Arduino programming environment)
- ESP32 development board

 Prototype Testing

The prototype was tested under normal room-temperature conditions of approximately 28°C–29°C.

During testing:

- Temperature readings were displayed on the OLED screen.
- The system identified the temperature as being above the configured range.
- The red LED was activated.
- The buzzer generated an audible alert.

Testing limitation: Physical validation under controlled cold conditions of 2°C–8°C is pending. Further testing and calibration are required before considering the prototype suitable for actual vaccine-storage applications.

 Repository Structure

- "Code/" – Arduino IDE source code.
- "Documentation/" – Project report and technical documents.
- "Images/" – Prototype photographs.
- "Circuit_Diagram/" – Circuit connections and diagrams.

 Future Scope

- IoT-based remote temperature monitoring.
- Mobile notifications and alerts.
- Temperature data logging and historical analysis.
- Battery backup for uninterrupted monitoring.
- Improved PCB design and compact enclosure.
- Further validation under controlled temperature conditions.

 Application Areas

- Vaccine storage facilities.
- Healthcare centres.
- Medical transportation.
- Pharmaceutical storage environments.

👥 Team Members & Contributions

This project was developed collaboratively by Team Rizz Hackers as part of the Fusion 24-Hour Hackathon.

Team Member| Role
Ajitha Brunthasri R.| Team Leader
Vitharsshana T.| Team Member
Subashree S.| Team Member
Pooja A. P.| Team Member
Adolf Mathew Pele L. S.| Team Member

Team Collaboration

The team collaborated throughout the project development process, including:

- Problem identification and solution planning.
- Hardware component selection and integration.
- ESP32 programming and prototype development.
- Testing and troubleshooting.
- Project documentation and presentation.

Team Name: Rizz Hackers

Project: Smart Vaccine Guard

Event: Fusion 24-Hour Hackathon

Theme: Healthcare and Assistive Technology
