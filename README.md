# AI-Based Health Parameter Anomaly Detection Using ESP8266 & KiwisIoT

An IoT-based anomaly detection prototype using NodeMCU ESP8266, DHT11, and MPU6050 sensors to monitor environmental parameters and physical movement through the KiwisIoT cloud dashboard.

## About the Project

Monitoring environmental conditions and physical movement can help users observe changes in their daily activity patterns.

This project uses a DHT11 sensor to measure surrounding temperature and humidity, while the MPU6050 sensor detects physical movement through acceleration measurements.

The NodeMCU ESP8266 processes the sensor readings and applies threshold-based anomaly detection to identify unusual movement conditions.

The system monitors:

- Temperature (°C)
- Humidity (%)
- X-axis acceleration
- Y-axis acceleration
- Z-axis acceleration
- Movement status

The collected information is uploaded to the KiwisIoT cloud dashboard through Wi-Fi for remote monitoring.

## Components Required

| Component | Quantity |
|---|---:|
| NodeMCU ESP8266 | 1 |
| DHT11 Temperature and Humidity Sensor | 1 |
| MPU6050 Accelerometer and Gyroscope Sensor | 1 |
| Breadboard | 1 |
| Jumper Wires | As required |
| USB Cable | 1 |

## Component Connections

### DHT11 to NodeMCU ESP8266

| DHT11 Pin | NodeMCU Pin |
|---|---|
| VCC | 3V3 |
| DATA | D4 (GPIO2) |
| GND | GND |

### MPU6050 to NodeMCU ESP8266

| MPU6050 Pin | NodeMCU Pin |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SDA | D2 (GPIO4) |
| SCL | D1 (GPIO5) |
| AD0 | GND |

**Note:** If using a bare DHT11 sensor instead of a module, add the required pull-up resistor between DATA and VCC.

## Working Process

1. The DHT11 sensor measures surrounding temperature and humidity.
2. The MPU6050 measures acceleration along the X, Y, and Z axes.
3. The NodeMCU ESP8266 collects readings from both sensors.
4. The ESP8266 calculates movement intensity from acceleration changes.
5. The system compares the sensor readings with configured thresholds.
6. When unusual movement is detected, the system updates the anomaly status.
7. The ESP8266 connects to Wi-Fi and uploads the monitoring data to KiwisIoT.
8. Users can monitor the readings remotely through the cloud dashboard.

## Anomaly Detection Logic

The project uses a lightweight threshold-based detection method.

| Condition | Status |
|---|---|
| Readings within configured limits | Normal |
| Movement intensity exceeds configured threshold | Movement Anomaly |

The movement threshold must be calibrated according to sensor placement and normal movement patterns.

**Note:** This implementation uses threshold-based anomaly detection, not a trained machine-learning model.

## KiwisIoT Dashboard Output

The project uses the following dashboard channels:

| Channel | Parameter | Description |
|---|---|---|
| 0 | Temperature | Surrounding temperature in °C |
| 1 | Humidity | Relative humidity in % |
| 2 | Body Movement Status | 0 = Normal, 1 = Movement Anomaly |

The KiwisIoT dashboard allows users to monitor temperature, humidity, and movement status remotely.

## Project Applications

- Physical movement monitoring prototypes.
- Environmental condition monitoring.
- IoT-based activity monitoring experiments.
- Remote sensor monitoring systems.
- Educational healthcare IoT projects.
- Embedded systems and anomaly detection demonstrations.

## Conclusion

The AI-Based Health Parameter Anomaly Detection System demonstrates how NodeMCU ESP8266, DHT11, and MPU6050 sensors can be integrated to monitor environmental conditions and physical movement.

With KiwisIoT cloud integration, users can remotely observe temperature, humidity, and movement status through a single dashboard.

This project provides a foundation for exploring IoT-based monitoring and anomaly detection techniques.

**Important Limitation:** This is an educational prototype, not a medical device. It does not measure heart rate, SpO₂, blood pressure, or clinical body temperature. The DHT11 measures surrounding temperature and humidity. The current implementation uses threshold-based detection rather than trained AI/ML.

## Project Link:https://www.hackster.io/prakatheesh2105/aiotbased-health-parameter-anomaly-detect-esp8266-kiwisiot-8f881c

KiwisIoT Platform: https://kiwisiot.in/

## Learn More

Explore more IoT projects and hardware experiments:

https://github.com/Kiwistron/KiwisIoT-Projects

