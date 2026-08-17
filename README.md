# IIoT Predictive Maintenance System: Edge-to-Cloud Integration

An Industrial Internet of Things (IIoT) prototype integrating Edge hardware with a Node-RED data processing pipeline and a Machine Learning model to detect potential machine anomalies or failures in real-time.

This project is built to simulate telemetry environments in manufacturing and automotive sectors, ranging from sensor data acquisition to monitoring control dashboards.

## System Architecture

The system consists of three interconnected primary layers:

1. **Edge Device (ESP32 / C++ Microcontroller)**
   Simulates an industrial machine by continuously transmitting 9 telemetry sensor metrics every 3 seconds. Data is structured in JSON format and transmitted using the MQTT protocol.
2. **Middleware & Dashboard (Node-RED)**
   Acts as the data orchestrator. It subscribes to the MQTT broker, parses the JSON message stream, forwards it to the AI service via an HTTP POST request, and renders the machine status on a graphical user interface dashboard.
3. **AI Inference API (Python / Flask & Scikit-Learn)**
   A local REST API service running a **Random Forest Classifier** model. This model was previously trained on historical predictive maintenance datasets to analyze incoming telemetry metrics and return machine status predictions (`0` = Normal, `1` = Failure Indication).

## Tech Stack

- **Hardware/IoT:** ESP32, C/C++, MQTT, ArduinoJson, PubSubClient.
- **Middleware:** Node-RED, Node-RED Dashboard.
- **Machine Learning:** Python, Scikit-Learn, Pandas, Jupyter Notebook.
- **Backend:** Flask, Joblib.

## Repository Structure

- `/dataset` : Contains the raw CSV dataset for AI model training.
- `/model` : Stores the exported Random Forest model (`.pkl`).
- `/esp32_telemetry` : Arduino source code (C++) for the ESP32 edge device.
- `Predictive_Maintenance.ipynb` : Notebook detailing data preprocessing and model training.
- `app.py` : Flask server wrapping the AI model into a REST API.
- `flows.json` : Exported Node-RED workflow for easy replication and import.

## Getting Started

**1. Setting Up the Local AI Server:**
Ensure Python is installed. Install the required dependencies:

```bash
pip install -r requirements.txt
python app.py
```

The server will run at `http://127.0.0.1:5000`.

**2. Running the Edge Device (ESP32):**

Open esp32_telemetry.ino using the Arduino IDE. Update the ssid and password variables with your local WiFi credentials. Upload the program to the ESP32 board. Ensure the device connects to the network and begins publishing MQTT data.

**3. Configuring Node-RED:**

- Launch Node-RED by typing `node-red` in your terminal.
- Open the Node-RED interface in your browser (`http://localhost:1880`).
- Click the menu icon (three horizontal lines) > Import, then upload the `flows.json` file.
- Click **Deploy**.
- Open the UI Dashboard at `http://localhost:1880/ui` to view real-time temperature monitoring and AI prediction statuses.
