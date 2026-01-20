# IoT-Based Smart Ambient Street Lighting System with Real-Time Energy Monitoring and Billing

---

## Overview  

Conventional street lighting systems operate on fixed schedules and constant brightness levels, leading to significant energy wastage during daylight hours, early mornings, and low-traffic periods. These systems lack adaptability and centralized monitoring, making them inefficient and unsuitable for modern smart city infrastructure.

This project presents an IoT-based Smart Ambient Street Lighting System that automatically adjusts street light brightness based on ambient light conditions and provides real-time energy monitoring, electricity billing calculation, and monthly cost prediction. The system integrates ESP32, MQTT, and Node-RED to implement a complete smart lighting and energy analytics solution.

---

## Features  

- Automatic brightness control based on ambient light intensity  
- Three-level lighting operation: bright, medium, and dark conditions  
- Real-time power and energy monitoring  
- Dynamic electricity billing calculation  
- Monthly energy and cost prediction  
- CSV-based data logging with persistence across system restarts  
- Interactive Node-RED dashboard for real-time visualization  

---

## Demo Video  

A demonstration video of the system is available at the following link:

https://drive.google.com/file/d/1Emw-Q7V1Aj-YgyU7SiHUm2bItla7_a4R/view?usp=sharing

---

## System Architecture  

The system follows a three-layer Internet of Things (IoT) architecture.

### Sensing Layer  
- ESP32 microcontroller  
- Light Dependent Resistor (LDR) for ambient light sensing  
- LEDs (4x) as output actuators  

### Communication Layer  
- WiFi connectivity using ESP32  
- MQTT protocol for lightweight message transmission  
- Public MQTT broker: `broker.emqx.io`  

### Application Layer  
- Node-RED for backend processing and control logic  
- Node-RED Dashboard 2.0 for real-time visualization and monitoring  

---

## Hardware Components  

| Component | Description |
|----------|-------------|
| ESP32 | Dual-core microcontroller with integrated WiFi and Bluetooth |
| LDR | Measures ambient light intensity |
| LEDs (4x) | Simulate street lighting stages |
| Resistors | 220 Ω resistors for LEDs |
| Breadboard and Jumper Wires | Circuit prototyping |

---

## Software Stack  

- Arduino IDE – Firmware development for ESP32  
- MQTT (EMQX Broker) – Message-oriented middleware  
- Node-RED – Flow-based programming environment  
- Node-RED Dashboard 2.0 – Web-based visualization interface  

---

## Lighting Control Logic  

Ambient light is categorized into three operating conditions:

| Condition | LDR Range | LEDs ON | Simulated Power | Description |
|----------|-----------|---------|-----------------|-------------|
| Very Bright | High | 0 | 0 W | Energy saving mode |
| Medium Light | Moderate | 2 | 40 W | Partial illumination |
| Very Dark | Low | 4 | 80 W | Maximum illumination |

The ESP32 continuously reads analog values from the LDR and updates the LED states according to predefined threshold levels.

---

## MQTT Topic Structure  

| Topic | Description |
|------|-------------|
| `JK/Sensors/LDR` | Publishes raw LDR analog values |
| `JK/Sensors/LEDs` | Publishes number of active LEDs |
| `JK/Sensors/Condition` | Publishes lighting condition string |

---

## Energy Modeling  

Since no physical energy sensor is used in this prototype, a simulated power model is implemented.

Assumption: Each LED represents a 20 W real-world street lamp.

Power calculation:
```
Power (W) = Number of LEDs × 20
```


| LEDs ON | Simulated Power |
|--------|-----------------|
| 0 | 0 W |
| 2 | 40 W |
| 4 | 80 W |

---

## Energy Consumption Calculation  

Energy is calculated every second in a Node-RED Function Node using the following equation:

```
Energy (Wh) = Power (W) × Time (hours)
Time = 1 / 3600 hours
```


The cumulative energy value is maintained using Node-RED context storage:
```
Total Energy = Previous Energy + Current Energy Increment
```


---

## Data Logging and Persistence  

Energy data is periodically stored in a CSV file named `energy_log.csv` to ensure persistence across system restarts.

Logging interval: every 2 minutes  

On system startup, the last recorded energy value is read from the CSV file and restored into the system. During runtime, power and energy values are continuously calculated and appended to the CSV file in the following format:

```
timestamp,on_time_sec,avg_led_count,energy_wh
```

This mechanism simulates the behavior of a real electricity meter.

---

## Billing Calculation  

The electricity tariff is assumed to be ₹5 per unit (1 kWh).

Calculation steps:

```
Energy (kWh) = Energy (Wh) ÷ 1000
Bill Amount (₹) = Energy (kWh) × 5
```


The current bill amount is displayed dynamically on the Node-RED dashboard.

---

## Monthly Cost Prediction  

Monthly energy consumption is estimated using the average hourly energy usage:

```
Monthly Energy = Average Hourly Energy × 720
Expected Monthly Bill = Monthly Energy × 5
```


This approach provides a realistic forecast based on recent system behavior.

---

## Dashboard Visualization  

The Node-RED dashboard provides the following real-time information:

- Ambient light intensity (LDR gauge)  
- Lighting condition status  
- Current power consumption  
- Total energy consumed  
- Current electricity bill amount  
- Expected monthly electricity bill  
- Historical energy consumption trend  

---

## Results  

The system successfully performs automatic lighting control based on ambient light conditions and provides real-time monitoring of power usage, energy consumption, billing, and monthly prediction. CSV-based logging ensures reliable data persistence and enables long-term analysis.

---

## Applications  

- Smart street lighting systems  
- Smart city infrastructure  
- Energy-efficient public lighting  
- Smart campuses and buildings  

---

## Future Enhancements  

- Cloud-based data storage using Firebase or MongoDB  
- Manual override and remote control through the dashboard  
- Time-based scheduling and adaptive control algorithms  

---




