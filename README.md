# Smart Restaurant Food Temperature Monitoring System

## Project overview
This student prototype monitors a refrigerated food-storage area. An ESP32 reads a DS18B20 digital temperature sensor every two seconds. If the measured temperature is above the prototype threshold of 5.0 °C, the red LED and buzzer turn on. Otherwise, the green LED remains on. The reading and status are printed to the Serial Monitor.

## Research question
How can a low-cost microcontroller-based monitoring prototype help restaurant staff notice temperature deviations in refrigerated food storage?

## Aim
To design and simulate a simple temperature-monitoring and warning system for restaurant refrigerated storage.

## Objectives
1. Review food-hygiene guidance on temperature control and cold-chain management.
2. Select suitable components for a basic monitoring prototype.
3. Build and simulate the circuit in Wokwi.
4. Test normal, high-temperature and sensor-error conditions.
5. Discuss benefits, limitations and possible improvements.

## Components
- ESP32 DevKit V1
- DS18B20 digital temperature sensor
- 4.7 kΩ pull-up resistor for the DS18B20 data line
- Green LED and 220 Ω resistor
- Red LED and 220 Ω resistor
- Piezo buzzer
- Wokwi simulator

## Pin connections
| Component | ESP32 connection |
|---|---|
| DS18B20 DQ | GPIO 4 |
| DS18B20 VCC | 3V3 |
| DS18B20 GND | GND |
| 4.7 kΩ pull-up | Between DQ and 3V3 |
| Green LED anode (through 220 Ω) | GPIO 27 |
| Red LED anode (through 220 Ω) | GPIO 26 |
| Buzzer + | GPIO 25 |
| LED cathodes and buzzer - | GND |

## Simulation procedure
1. Create a new ESP32 project at https://wokwi.com/.
2. Replace `sketch.ino` with the supplied firmware.
3. Open `diagram.json` and replace its contents with the supplied diagram.
4. Add the libraries listed in `libraries.txt` if Wokwi does not resolve them automatically.
5. Start the simulation and open the Serial Monitor.
6. Click the DS18B20 sensor and change its temperature to test the alarm.

## Test plan
| Test | Sensor setting | Expected result |
|---|---:|---|
| T1: normal storage | 4.0 °C | Serial status NORMAL; green LED on; buzzer off |
| T2: threshold boundary | 5.0 °C | NORMAL; green LED on; buzzer off |
| T3: high temperature | 8.0 °C | WARNING; red LED on; buzzer on |
| T4: sensor disconnected | No sensor reading | Sensor error message; alarm on |

These are expected simulation outcomes. Replace them with actual observations after running the simulation.

## Limitations
This is a simulation and educational prototype, not a calibrated food thermometer, certified alarm, HACCP validation system or substitute for required manual checks. A sensor mounted in air may not represent the core temperature of food. Real deployment would require calibrated probes, suitable placement, data logging, network notifications, backup power, maintenance and validation against the restaurant's food-safety procedures. The 5 °C threshold is a design setting for this prototype, not a universal legal limit for every food.

## References
- European Parliament and Council (2004). Regulation (EC) No 852/2004 on the hygiene of foodstuffs. Available at: https://eur-lex.europa.eu/eli/reg/2004/852/oj (Accessed: 14 December 2026).
- Ministry of Agriculture of the Republic of Latvia (n.d.). Hygiene guidelines (Higiēnas vadlīnijas). Available at: https://www.zm.gov.lv/lv/media/1413/download (Accessed: 14 December 2026).
- Wokwi (n.d.). Supported Hardware. Available at: https://docs.wokwi.com/getting-started/supported-hardware (Accessed: 14 December 2026).
