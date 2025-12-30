# ESP32 MQ2 Gas Sensor Dashboard

This project is an IoT-based Gas Monitoring System using an ESP32 microcontroller and an MQ2 gas sensor. It features a responsive web-based dashboard to visualize real-time gas levels.

## Features

*   **Real-time Monitoring**: Displays live gas level readings from the MQ2 sensor.
*   **Web Dashboard**: A clean, responsive interface hosted directly on the ESP32.
*   **Visual Indicators**: Color-coded scale (Low, Medium, High) with a dynamic arrow indicator.
*   **Theme Support**: Toggle between Dark Mode and Light Mode.
*   **Power Control**: Soft "Power" toggle to enable/disable sensor data transmission without unplugging the device.
*   **REST API**: Exposes JSON endpoints for sensor data and control.

## Hardware Requirements

*   ESP32 Development Board
*   MQ2 Gas Sensor Module
*   Jumper Wires
*   Breadboard (optional)

## Software Requirements

*   Arduino IDE (or PlatformIO)
*   ESP32 Board utilization (Installe via Board Manager)
*   **Libraries**:
    *   `WiFi.h` (Built-in)
    *   `WebServer.h` (Built-in)
    *   `ESPmDNS.h` (Built-in)
    *   `ArduinoJson` (Install via Library Manager)

## Pin Configuration

| Component | ESP32 Pin | Description       |
| :-------- | :-------- | :---------------- |
| MQ2 A0    | GPIO 34   | Analog Input Pin  |
| VCC       | 3.3V / 5V | Power Supply      |
| GND       | GND       | Ground            |

## Setup & usage

1.  **Clone the Repository**:
    ```bash
    git clone <repository-url>
    ```
2.  **Open in Arduino IDE**:
    Open the `MQ2.ino` file.
3.  **Configure WiFi**:
    Locate the following lines in `MQ2.ino` and replace with your network credentials:
    ```cpp
    const char* ssid = "YOUR_WIFI_SSID";
    const char* password = "YOUR_WIFI_PASSWORD";
    ```
4.  **Install Libraries**:
    Go to **Sketch > Include Library > Manage Libraries** and install `ArduinoJson`.
5.  **Upload**:
    Connect your ESP32 and click Upload.
6.  **Access Dashboard**:
    Open the Serial Monitor (115200 baud) to view the assigned IP address. Enter that IP address in your web browser.

## API Endpoints

*   `GET /sensorData`: Returns JSON object with `gasValue`.
*   `GET /powerToggle`: Toggles the monitoring state and returns status.

## License

This project is open source.
