# Assembly Instructions: Portable GPS Tracker

Now that we have the finalized parts list and the logic updated, here is a step-by-step assembly guide to help you build the Portable GPS Tracker.

## Step 1: Prepare the Power Supply

- **Modify the 9V Clip:** Take your 9V Battery Clip and cut the red wire in the middle.
- **Add the Switch:** Solder the two ends of the cut red wire to the terminals of the DaierTek Rocker Switch.
- **Connect Voltmeter:** Twist the Red and Yellow wires of the Digital Voltmeter together and attach them to the battery side of the switch. Attach the Black voltmeter wire to the battery clip's black wire.
- **Connect to Nano:** Solder (or plug into the expansion shield) the final end of the Red wire to VIN and the Black wire to GND.

## Step 2: Wire the Sensors (I2C & UART)

- **MPU-6050 (I2C):** Connect VCC to 5V, GND to GND, SCL to A5, and SDA to A4.
- **NEO-6M GPS (UART):** Connect VCC to 5V, GND to GND. Connect TX to D4 and RX to D3 (this allows the `SoftwareSerial` library to communicate).
- **SD Card Module (SPI):** Connect VCC to 5V and GND to GND. Follow the SPI pins: MISO to D12, MOSI to D11, SCK to D13, and CS to D10.

## Step 3: Install Status Indicators

- **External LED:** Connect the positive (long) leg of your Metal Indicator LED to Pin D5 and the negative (short) leg to GND.

## Step 4: Software Setup

1. Open the Arduino IDE and install the `TinyGPS++` and `MPU6050_tockn` libraries via the Library Manager.
2. Upload the updated code provided in our previous discussion.
3. Insert your Micro SD Card into the slot.