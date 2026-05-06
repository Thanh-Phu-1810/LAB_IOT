# Lab9: WiFi ESP8266 IoT System

A modular IoT control system based on ESP8266 (NodeMCU) with local web interface and cloud connectivity via Adafruit IO MQTT. The system operates in a non-blocking event-driven architecture for reliable operation.

## Project Overview

This project implements:
- **Dual WiFi Mode**: Acts as both AP (for local configuration) and STA (for internet connectivity)
- **Local Web Dashboard**: Real-time sensor monitoring and LED control via web interface
- **Cloud Integration**: Publishes sensor data to Adafruit IO MQTT
- **Serial Communication**: Receives sensor data from external devices (STM32 or similar)
- **LED Management**: GPIO-based LED control with auto-blink capabilities
- **Non-blocking Architecture**: All modules run concurrently without blocking operations

## Hardware Setup

**ESP8266 (NodeMCU v2)**
- Pin D5 (GPIO14): RX from external sensor device
- Pin D6 (GPIO12): TX to external sensor device  
- Pin 2 (GPIO2): Main LED (Active LOW)
- Pin 5 (GPIO5): Busy indicator LED
- GND: Common ground with sensor device

## Project Structure

```
src/
├── main.cpp              # Main coordinator loop
├── wifi_manager.cpp      # WiFi AP/STA management
├── web_server.cpp        # Local HTTP server
├── mqtt_manager.cpp      # Adafruit IO MQTT client
├── comm.cpp              # Serial communication handler
└── led.cpp               # LED control logic

include/
├── config.h              # Configuration (currently minimal)
├── index_html.h          # Embedded web dashboard
└── [*.h]                 # Module headers
```

## Core Modules

### WiFi Manager (`wifi_manager.cpp`)
- **AP Mode**: Broadcasts `ESP8266_AP` network with password `12345678`
- **STA Mode**: Connects to external WiFi networks for internet access
- **Status**: `WiFi.status() == WL_CONNECTED` indicates internet connectivity
- Non-blocking connection attempt with 15-second timeout

### Web Server (`web_server.cpp`)
- **Port**: 80 (HTTP)
- **Local IP**: `192.168.4.1` (AP mode)
- **Endpoints**:
  - `GET /` - Serves embedded HTML dashboard
  - `POST /config_wifi` - Configure WiFi credentials
  - `GET /sensor` - JSON response with current temperature
  - `GET /led/set?pin=X&state=Y` - Control LED (on/off/auto)

### Serial Communication (`comm.cpp`)
- **Baudrate**: 115200
- **Protocol**: `!TAG:VALUE#` format
- **Command Examples**:
  - `!TEMP:25#` → Sets temperature to 25°C
  - `a` → Signal LED off (lowercase)
  - `A` → Signal LED on (uppercase)
- **Behavior**: Automatically publishes to MQTT when WiFi is connected

### MQTT Manager (`mqtt_manager.cpp`)
- **Server**: io.adafruit.com:1883
- **Credentials**: Configured in mqtt_manager.cpp
- **Feeds**:
  - `temperature` - Temperature sensor readings
  - `light` - LED/light status
- **Auto-reconnect**: Attempts reconnection every 5 seconds if disconnected
- **Subscription**: Listens for commands on light feed

### LED Control (`led.cpp`)
- **Pin 2**: Main LED (Active LOW for NodeMCU)
- **Pin 5**: Busy indicator
- **Modes**:
  - Manual control: On/Off via web API
  - Auto mode: 50ms blink interval
- **State Management**: Non-blocking blink using millis()

## Data Flow

```
[Sensor Device]
      ↓ (Serial: !TEMP:25#)
[COMM Module]
      ↓ (current_temperature variable)
┌─────┴─────┐
│           │
[Web UI]   [MQTT]
│           │
Local     Cloud
Control   Monitor
```

## Quick Start

1. **Hardware Connection**:
   - Connect sensor TX to ESP8266 D5
   - Connect sensor RX to ESP8266 D6
   - Ensure common GND

2. **Configuration**:
   - Update Adafruit IO credentials in `src/mqtt_manager.cpp`:
     - `AIO_USERNAME`
     - `AIO_KEY`

3. **Build & Upload**:
   ```bash
   pio run              # Build
   pio run -t upload    # Upload to device
   ```

4. **Initial Setup**:
   - Connect to `ESP8266_AP` WiFi (password: `12345678`)
   - Open `192.168.4.1` in browser
   - Configure your WiFi network credentials
   - Device will attempt to connect and upload data to Adafruit IO

5. **Monitoring**:
   - Serial monitor: `115200` baud
   - Watch log tags: `[WIFI]`, `[MQTT]`, `[COMM]`, `[WEB]`

## Features

- ✅ Dual WiFi mode (AP + STA simultaneous)
- ✅ Non-blocking all operations
- ✅ Automatic MQTT reconnection
- ✅ Web-based LED control
- ✅ Real-time sensor monitoring
- ✅ Cloud data integration
- ✅ Serial debug logging
- ✅ Modular architecture for easy maintenance

## Troubleshooting

| Issue | Solution |
|-------|----------|
| Cannot connect to WiFi | Check credentials in web interface; verify signal strength |
| MQTT connection fails | Verify Adafruit IO credentials; check internet connection |
| Sensor data not received | Check serial connection; verify !TAG:VALUE# format |
| LED not responding | Check GPIO pins; verify Active LOW logic for Pin 2 |

## Dependencies

- ESP8266 Arduino Core 2.x
- PubSubClient (MQTT)
- Adafruit MQTT Library

## License

Educational IoT project
