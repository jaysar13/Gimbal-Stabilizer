# 2-Axis IMU Gimbal Stabilizer

In this project, I built a servo-driven platform that actively stays level using real-time motion sensing and closed-loop control.

## What it does

- Reads roll and pitch angles from a 6-axis IMU (MPU6500) in real time
- Calculates tilt angle from raw accelerometer data using trigonometry
- Continuously commands two servos to counteract detected tilt, keeping the platform level as the base is moved
- Applies exponential moving average smoothing to reduce sensor noise and jitter

## Why I built this

I wanted to build a real (and first) closed-loop control system. This project interested me becuase it incorporated the output (servo position) continuously reacting to live sensor input, rather than following a pre-set sequence. This is the same core control concept used in real vehicle stability systems and camera stabilizers.

## Hardware

- ESP32 dev board
- GY-6500 (MPU6500) 6-axis accelerometer/gyroscope module
- 2x servo motors (MG90S). Found the metal gears to work better than the SG90's plastic ones
- Portable USB power bank (servos require more current than a laptop USB port reliably supplies)

## How it works

The accelerometer measures how gravity's pull is distributed across the X, Y, and Z axes. Since gravity always points straight down at a known strength, the ratio of that pull across axes reveals the exact tilt angle via trigonometry (`atan2`). Each servo is calibrated to its own physical center position, then commanded to move opposite to the measured tilt, recalculated ~50 times per second, so the platform actively resists tilting as the base moves.

## Demo
<img width="2773" height="2486" alt="IMG_6826" src="https://github.com/user-attachments/assets/ad8a455b-1695-4dec-9f58-2272dc34bb4d" />

https://github.com/user-attachments/assets/9df2b5fe-86e3-4a89-9eae-e6f2961f64b6







## How to run it

1. Open the `.ino` file in the Arduino IDE with ESP32 board support installed
2. Wire the IMU (I2C: SDA→21, SCL→22) and both servos (signal→18 and 19)
3. Power the servos from a source separate from the ESP32's programming USB connection (e.g. a USB power bank) to avoid brownout resets
4. Upload and test by tilting the IMU by hand before mounting

## Tools used

C++ (Arduino/ESP32), I2C communication, trigonometry, closed-loop control, exponential moving average filtering
