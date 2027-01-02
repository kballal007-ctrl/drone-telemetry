# Drone telemetry payload

A sensor payload for a quadcopter I'm designing. An ESP32 reads GPS, pressure, temperature, humidity and acceleration, and a Python server shows the readings on a live dashboard with a map.

I prototyped it for SacredHand Canada, a charity in Mississauga that runs a food bank. The goal is to record delivery routes so different drivers' routes can be compared for time and distance. It hasn't recorded any real routes yet.

## Status

The payload works on a breadboard, connected to a laptop by USB. It hasn't flown yet. The frame is designed in SolidWorks and the next step is printing an arm and load testing it.

## How it works

1. `firmware/ip_gps/ip_gps.ino` runs on the ESP32. It reads the sensors about once per second and prints one `Name: value` line per reading at 115200 baud.
2. `server/server.py` reads those lines from the USB port and sends each one to the browser with Flask-SocketIO.
3. `server/templates/index.html` updates the numbers and moves the marker on a Leaflet map. It also works out barometric altitude from the pressure.

## Wiring

| Part | Connection | ESP32 pin |
|---|---|---|
| NEO-6M GPS | TX | GPIO 16 |
| NEO-6M GPS | RX | GPIO 17 |
| BME280 (I2C address 0x76) | SDA, SCL | GPIO 21, GPIO 22 |
| MPU6050 (I2C address 0x68) | SDA, SCL | GPIO 21, GPIO 22 |

All three run on 3.3 V.

## Reading the MPU6050 without its library

The accelerometer library gave me zeros on every axis. The sensor was fine, so I read it directly:

1. Write 0 to register `0x6B` to wake it up.
2. Read 6 bytes starting at register `0x3B`.
3. Join each pair of bytes into a signed 16-bit number, divide by 16384 to get g, and multiply by 9.81 to get m/s².

Lying flat, the board reads about 10.3 m/s² on Z. It should be 9.81, so it still needs calibrating.

## Running it

You need the TinyGPSPlus and Adafruit BME280 libraries in the Arduino IDE.

1. Unplug the two GPS data wires, upload the sketch, then plug them back in. The upload failed for me with them connected.
2. Close the Serial Monitor so the port is free.
3. Set your port in `server/server.py` (mine is `COM4`).
4. Run:

```
cd server
pip install -r requirements.txt
python server.py
```

5. Open `localhost:5000`.

## Demo

[sacredhand-delivery-monitor-demo.vercel.app](https://sacredhand-delivery-monitor-demo.vercel.app) is the same dashboard with made-up data, so you can see it without the hardware. Nothing in it is a real delivery. The code is in `demo/index.html`.

## Next steps

- Move it from the breadboard to a soldered board
- Log to a microSD card so a full trip can be replayed
- Print and load test the frame arm
- First flight
