ESP32 Wi-Fi Gas & Smoke Detection System

Rajan Robotics | ESP32 Project 10

Overview

This project demonstrates an IoT-based gas and smoke monitoring prototype using an ESP32 DevKit V1 and an MQ-2 gas sensor module.

The MQ-2 sensor responds to certain combustible gases and smoke. ESP32 reads the analog sensor output and compares it against a configurable threshold.

When the threshold is crossed, an LED and buzzer provide an alert. A Wi-Fi web dashboard displays the live ADC reading and alert status on a smartphone or computer.

The ESP32 operates as a Wi-Fi Access Point, so an external internet connection is not required.

Features

- MQ-2 gas and smoke sensing
- Analog sensor value monitoring
- Adjustable detection threshold
- LED warning indication
- Buzzer alert
- Wi-Fi-based web dashboard
- Smartphone monitoring
- No internet connection required

Components Required

Component| Quantity
ESP32 DevKit V1| 1
MQ-2 gas/smoke sensor module| 1
LED| 1
220Ω resistor| 1
10KΩ resistor| 1
20KΩ resistor| 1
Active buzzer module| 1
Breadboard and jumper wires| As required

Circuit Connections

MQ-2 Sensor

MQ-2 Pin| ESP32 Connection
VCC| VIN / 5V
GND| GND
AO| GPIO 34 through voltage divider
DO| Not connected

Voltage Divider

Use a 10KΩ and 20KΩ resistor:

- MQ-2 AO → 10KΩ → GPIO 34 junction
- GPIO 34 junction → 20KΩ → GND

This reduces a possible 5V analog output to approximately 3.33V.

Connect all grounds together.

LED and Buzzer

Component| ESP32 Connection
LED anode through 220Ω| GPIO 18
LED cathode| GND
Buzzer signal| GPIO 19
Buzzer GND| GND

Use a buzzer module compatible with 3.3V GPIO logic. Use a transistor driver if the buzzer requires more current than an ESP32 GPIO can safely provide.

Required Software

- Arduino IDE
- ESP32 board package
- ESP32 Dev Module board selection

No additional Arduino libraries are required.

Wi-Fi Configuration

Parameter| Value
SSID| Rajan_Robotics
Password| RR123456
ESP32 IP Address| 192.168.4.1
Dashboard URL| http://192.168.4.1

Working Principle

1. MQ-2 responds to certain combustible gases and smoke.
2. The sensor module produces an analog output.
3. ESP32 reads the analog value through GPIO 34.
4. The program compares the reading against the configured threshold.
5. If the threshold is crossed, the LED and buzzer are activated.
6. The web dashboard displays the sensor reading and alert status.

Sensor Calibration

The default threshold in the program is 1800. This is an example starting value, not a calibrated gas concentration.

1. Allow the sensor to stabilize.
2. Observe the ADC readings in clean air.
3. Follow the manufacturer's initial conditioning instructions.
4. Determine appropriate thresholds using safe, controlled calibration procedures.
5. Adjust "GAS_THRESHOLD" and "HYSTERESIS" in the sketch.
6. Verify the direction of the analog reading change for your module.

The ADC value is not a direct measurement in ppm. Accurate gas concentration measurement requires appropriate calibration and additional compensation.

Sensor Warm-Up

The MQ-2 contains a heated sensing element.

- Follow the manufacturer's recommended initial conditioning period. Initial conditioning can require 24 hours or more, depending on the sensor specification.
- Allow sufficient stabilization time during subsequent use.
- Use a suitable regulated 5V power supply capable of handling the sensor heater current.

How to Use

1. Assemble the circuit according to the connection table.
2. Install the ESP32 board package.
3. Select ESP32 Dev Module.
4. Upload "ESP32_Gas_Smoke_Detection.ino".
5. Open Serial Monitor at 115200 baud.
6. Connect your smartphone to "Rajan_Robotics".
7. Enter password "RR123456".
8. Open "http://192.168.4.1".
9. Monitor the ADC value and alert status.

Learning Outcomes

- MQ-2 sensor interfacing
- Analog input and ADC
- Voltage divider design
- Sensor warm-up and calibration
- Conditional programming
- LED and buzzer interfacing
- ESP32 Wi-Fi Access Point
- Web server development
- Real-time IoT monitoring

Applications

- Educational gas sensing demonstrations
- Embedded systems experiments
- IoT sensor monitoring prototypes
- Gas sensor calibration experiments

Future Improvements

- OLED display for local readings
- Historical sensor reading graphs
- Adjustable alert threshold through dashboard
- Data logging
- Cloud-based notifications
- Multiple gas sensor integration

Safety Disclaimer

This project is an educational prototype only.

It is not a certified gas-leak detector, smoke alarm, fire alarm or life-safety device. Do not use it as a replacement for certified safety equipment. Never deliberately release combustible gas or create smoke for testing. Conduct experiments only in a suitable, controlled and supervised environment.

Project Information

Project: ESP32 Project 10
Developed by: Rajan Robotics
Category: ESP32 | IoT | Embedded Systems
Hardware: ESP32 DevKit V1 + MQ-2

Vision to Reality – Rajan Robotics