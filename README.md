# Portable GPS Tracker with Velocity & Acceleration

## Table of Contents

- [Portable GPS Tracker with Velocity \& Acceleration](#portable-gps-tracker-with-velocity--acceleration)
  - [Table of Contents](#table-of-contents)
  - [Key Features](#key-features)
  - [Wiring Diagram](#wiring-diagram)
    - [Written Connections](#written-connections)
    - [Visual Diagram (Mermaid)](#visual-diagram-mermaid)
  - [Parts list](#parts-list)

## Key Features

- **Location Tracking:** Uses the NEO-6M GPS module to record latitude, longitude, and ground speed.
- **Motion Sensing:** Uses the MPU-6050 accelerometer and gyroscope to measure acceleration and orientation.
- **Data Logging:** Saves tracking and motion data directly to a Micro SD card for offline analysis.
- **Compact Brain:** Powered by the Arduino Nano microcontroller, ideal for portable, low-power applications.

## Wiring Diagram

### Written Connections

1. **Power & Switch:**  
   - **9V Battery** positive wire connects to the **DaierTek Rocker Switch**.
   - Output from the Switch connects to the Nano's **VIN** pin.
   - **9V Battery** negative wire connects to the Nano's **GND** pin.
   - All external modules can be powered from the Nano's **5V** output pin.

2. **Voltmeter:**
   - **Red & Yellow Wires** → Connect to the battery side of the Rocker Switch.
   - **Black Wire** → Connect to the 9V Battery's negative wire (or Common Ground).

3. **Status Indicator (LED):**
   - **Positive (long leg)** → Nano **D5**
   - **Negative (short leg)** → Nano **GND**

4. **MPU-6050 (Accelerometer & Gyroscope - I2C):**
   - **VCC** → Nano **5V**
   - **GND** → Nano **GND**
   - **SCL** → Nano **A5**
   - **SDA** → Nano **A4**

5. **NEO-6M GPS Module (UART):**
   - **VCC** → Nano **5V** (or 3.3V depending on your specific breakout board version)
   - **GND** → Nano **GND**
   - **TX** → Nano **D4** (SoftwareSerial RX on Arduino)
   - **RX** → Nano **D3** (SoftwareSerial TX on Arduino)

6. **Micro SD TF Card Adapter (SPI):**
   - **VCC** → Nano **5V**
   - **GND** → Nano **GND**
   - **MISO** → Nano **D12**
   - **MOSI** → Nano **D11**
   - **SCK** → Nano **D13**
   - **CS** → Nano **D10**

### Visual Diagram (Mermaid)

```mermaid
graph TD
    subgraph Power_System
        BATT[9V Battery] --> |Red +| SW[DaierTek Rocker Switch]
        SW --> |Red +| VIN[Nano VIN Pin]
        BATT --> |Black -| GND[Nano GND]
        
        %% Voltmeter Connection
        BATT --- |Red/Yellow| VM[Digital Voltmeter]
        BATT --- |Black| VM
    end

    subgraph Sensors_and_Log
        VIN -.-> GPS[NEO-6M GPS]
        VIN -.-> MPU[MPU-6050]
        VIN -.-> SD[SD Module]
    end

    subgraph Status
        D5[Nano D5] --> LED[8mm Metal Status LED]
    end

    Power[USB Power Bank or Battery] -->|USB / VIN| Nano[Arduino Nano]
    Power -->|GND| GND[Common Ground]
    
    Nano -->|5V Out| 5VRail[5V Positive Rail]
    Nano -->|GND| GND
    
    5VRail -->|VCC| MPU[MPU-6050 Module]
    GND -->|GND| MPU
    Nano -->|A5 SCL| MPU
    Nano -->|A4 SDA| MPU
    
    5VRail -->|VCC| GPS[NEO-6M GPS Module]
    GND -->|GND| GPS
    GPS -->|TX| NanoD4[Nano D4 - Soft RX]
    Nano -->|D3 - Soft TX| GPS
    
    5VRail -->|VCC| SD[Micro SD Card Adapter]
    GND -->|GND| SD
    Nano -->|D12 MISO| SD
    Nano -->|D11 MOSI| SD
    Nano -->|D13 SCK| SD
    Nano -->|D10 CS| SD
```

## Parts list

- Total cost approximately $66

*Note: You will also need standard breadboards and jumper wires (not listed below), as well as a portable power source (e.g. a USB power bank).*

| Item | Description                                                                                                                                       | Ref URL                                                                                                | Approx USD price | Image                                                      |
| ---- | ------------------------------------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------ | ---------------- | ---------------------------------------------------------- |
| 1    | ELEGOO Presoldered Nano Board (ATmega328P, CH340) with USB Cable                                                                                  | [Amazon](https://www.amazon.com/gp/product/B0D5LYFRQP/ref=sw_img_1?smid=A2WWHQ25ENKVJ1&psc=1)          | $16              | ![Nano](images/nano.jpg)                                   |
| 2    | HiLetgo 3pcs Nano V3.0 3.0 Controller Terminal Adapter Expansion Board<br />Nano IO Shield Simple Extension Plate for Arduino Mano AVR ATMEGA328P | [Amazon](https://www.amazon.com/dp/B073JGV87F)                                                         | $7               | ![Nano Expansion Shield](images/nano-expansion-shield.jpg) |
| 3    | GY-NEO6MV2 NEO-6M GPS Module                                                                                                                      | [Amazon](https://www.amazon.com/gp/product/B0FWC1J7J4/ref=ox_sc_act_title_5?smid=ABNC1ZV0O9ATN&psc=1)  | $11              | ![GPS](images/gps.jpg)                                     |
| 4    | HiLetgo MPU-6050 3-Axis Accelerometer and Gyroscope Module                                                                                        | [Amazon](https://www.amazon.com/gp/product/B00LP25V1A/ref=ox_sc_act_title_4?smid=A30QSGOJR8LMXA&th=1)  | $12              | ![MPU6050](images/mpu6050.jpg)                             |
| 5    | HiLetgo Micro SD TF Card Adapter Reader Module (5-pack)                                                                                           | [Amazon](https://www.amazon.com/gp/product/B07BJ2P6X6/ref=ox_sc_act_title_3?smid=A30QSGOJR8LMXA&psc=1) | $7               | ![SD Card Adapter](images/sd_adapter.jpg)                  |
| 6    | 2 Pack Memory Card 8GB with Adapter, High Speed TF Card                                                                                           | [Amazon](https://www.amazon.com/gp/product/B0FDKSZ7N8/ref=ox_sc_act_title_2?smid=A3H995OFITYJ4F&th=1)  | $15              | ![SD Card](images/sd_card.jpg)                             |
| 7    | 0.28" LED Mini Digital DC Voltmeter                                                                                                               | [Amazon](https://www.amazon.com/dp/B08RYPRZFF)                                                         | $10              | ![Voltmeter](images/digital-voltmeter.jpg)                 |
| 8    | Gebildet 5pcs 8mm 3V-4.5V-5V-6V-7.5V-9VDC LED Metal Indicator Light Waterproof Signal Lamp                                                        | [Amazon](https://www.amazon.com/dp/B09L7W7HKL)                                                         | $8               | ![LED](images/indicator-led.jpg)                           |
| 9    | 3pcs 9V Battery Clip Connector with Switch                                                                                                        | [Amazon](https://www.amazon.com/dp/B0G1RXXM5J)                                                         | $6               | ![9V Clip](images/9v-battery-holder.jpg)                   |
| 10   | DaierTek Mini ON and Off Rocker Switch 12V 20A                                                                                                    | [Amazon](https://www.amazon.com/dp/B07S2QJKTX)                                                         | $8               | ![Rocker Switch](images/rocker-switch.jpg)                 |