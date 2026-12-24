# Prognosys Home: IoT-Powered Appliance Failure Prediction System

An ESP32-based dual-parameter monitoring prototype (**Team: Appliance Doctor**, Rajalakshmi Institute of Technology) that tracks **water/moisture presence** (`HW-038`) and **load current** (`ACS712`) to detect abnormal operating conditions and trigger an audible alert.

---

## System Architecture & Diagrams

### Block Diagram
![Block Diagram](docs/images/block_diagram.png)

### Circuit Diagram
![Circuit Diagram](docs/images/circuit_diagram.png)

### Program Flowchart
![Flowchart](docs/images/flowchart.png)

---

## Hardware Architecture

| Component | Qty | Interface / Pin (ESP32) | Role |
| :--- | :---: | :--- | :--- |
| **ESP32 Development Board** | 1 | `3.3 V`, `5 V (VIN)`, `GND` | ADC sampling, threshold logic, alert control |
| **HW-038 Water Sensor** | 1 | `AOUT → GPIO 32`, `VCC → 3.3 V`, `GND → GND` | Variable-resistance water/moisture detection |
| **ACS712 Current Sensor** | 1 | `VOUT → GPIO 34`, `VCC → 5 V`, `GND → GND` | Hall-effect load current measurement (`IP+`/`IP-` in series with motor) |
| **Buzzer** | 1 | `+ → GPIO 18`, `- → GND` | Audible alert on threshold violation |
| **DC Motor + Battery** | 1 | Series through `ACS712 IP+ / IP-` | Monitored electrical load |

---

## Technical Analysis & Engineering Improvements

Reviewing the original mini-project report and prototype revealed several hardware, firmware, and architectural issues addressed in this repository:

1. **Pinout Reconciliation (Diagram vs. Code)**:
   - The report's circuit diagram labeled `GPIO 36` / `GPIO 39`, whereas the wiring guide and firmware used `GPIO 32` (water) and `GPIO 34` (current). The firmware and documentation here standardize on **`GPIO 32`** (`ADC1_CH4`) and **`GPIO 34`** (`ADC1_CH6`).
2. **ACS712 5 V → ESP32 3.3 V ADC Protection**:
   - Powering the `ACS712` from `5 V` centers its quiescent output at `~2.5 V` (`2.38 V` measured) and can swing up to `~4.5 V` under high positive load—exceeding the ESP32's `3.3 V` GPIO rating.
   - **Recommended hardware fix**: Add a resistor voltage divider (e.g., `10 kΩ` top / `20 kΩ` bottom, `DIVIDER_GAIN = 1.5f`) between `ACS712 VOUT` and `GPIO 34` to scale `0–5 V` safely into `0–3.33 V`.
3. **Type-Safe Math & ADC Noise Filtering**:
   - Replaced `abs(float)` (which can truncate to `int` in Arduino) with `fabsf()`.
   - Added 32-sample averaging (`readAveragedVoltage`) and non-blocking `millis()` timing in [prognosys_home.ino](firmware/prognosys_home/prognosys_home.ino) to suppress DC motor switching noise.
4. **Included Zero-Current Calibration Sketch**:
   - Added [acs712_offset_calibration.ino](firmware/calibration/acs712_offset_calibration.ino) to measure `V_OFFSET` with zero load current before flashing the main firmware.

---

## Getting Started

### Option 1: Arduino IDE
1. Open `firmware/calibration/acs712_offset_calibration.ino`, flash to your ESP32 with no motor load, and record `Measured V_OFFSET` from the Serial Monitor (`115200` baud).
2. Update `V_OFFSET` (and `DIVIDER_GAIN` if using a voltage divider) in `firmware/prognosys_home/prognosys_home.ino`.
3. Flash `prognosys_home.ino` and monitor alerts at `115200` baud.

### Option 2: PlatformIO
```bash
pio run -t upload -t monitor
```

---

## Prototype & Output Results

### Breadboard Setup
![Breadboard Setup](docs/images/breadboard_setup.png)

### Water Level High Alert
![Output - Water High](docs/images/output_water_high.png)

### Load Current High Alert
![Output - Current High](docs/images/output_current_high.png)

### Both Water & Current High Alert
![Output - Both High](docs/images/output_both_high.png)

---

## Firmware

- **Original Report Code**: [prognosys_home_original.ino](firmware/original_report_code/prognosys_home_original.ino)
- **Improved Firmware** (32-sample ADC averaging, `fabsf()`, non-blocking `millis()`, divider scaling): [prognosys_home.ino](firmware/prognosys_home/prognosys_home.ino)
- **Zero-Current Calibration Sketch**: [acs712_offset_calibration.ino](firmware/calibration/acs712_offset_calibration.ino)

---

## Roadmap (IoT & Predictive Maintenance)
- Wi-Fi / MQTT / Blynk telemetry for remote dashboarding and push alerts
- Rolling baseline & rate-of-change anomaly detection (predicting motor stall/bearing wear before hard threshold failure)
- Relay cutoff stage for automated load protection on fault detection
- AC/DC voltage sensing (`P = V × I`) for real-time power and energy tracking
