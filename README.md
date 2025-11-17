# CG111A mBot Maze Navigation Project

An autonomous maze-solving robot built using the Makeblock mBot platform with color-based navigation, PID wall-following, and IR obstacle detection.

## Overview

This project implements an intelligent maze navigation system for the mBot robot that uses:
- **Color Detection**: RGB color sensing for directional waypoints
- **Wall Following**: PID control for maintaining distance from walls
- **Obstacle Avoidance**: Ultrasonic and IR sensors for collision prevention
- **Audio Feedback**: Celebratory "Happy Birthday" song upon completion

## Hardware Components

### Makeblock mBot
- **Microcontroller**: Arduino-compatible (ATmega328P)
- **Motor Driver**: Dual DC motor control (M1, M2)
- **Ultrasonic Sensor**: HC-SR04 on PORT_2 for distance measurement
- **Buzzer**: MeBuzzer for audio feedback
- **RGB LED Module**: For shining red, green, and blue light
- **IR Sensors**: For obstacle detection and color reading
  - A0, A1: RGB LED control
  - A2: Color sensor input
  - A3: IR obstacle detection

## Features

### 1. Color-Based Navigation

The robot uses an RGB sensor to detect colored waypoints and execute corresponding maneuvers:

| Color | Action | Description |
|-------|--------|-------------|
| **Red** | Turn Left | 90° left turn |
| **Orange** | U-Turn | 180° turn |
| **Green** | Turn Right | 90° right turn |
| **Purple** | Double Left Turn | Left turn → forward → left turn |
| **Blue** | Double Right Turn | Right turn → forward → right turn |
| **White** | Stop & Celebrate | Plays "Happy Birthday" and stops |

### 2. PID Wall Following

Implements a PD (Proportional-Derivative) controller to maintain a set distance from the wall:
- **Set Distance**: 7 cm from wall
- **Proportional Constant (Kp)**: 16
- **Derivative Constant (Kd)**: 4
- Dynamically adjusts left and right motor speeds based on ultrasonic readings

### 3. Obstacle Detection

Dual-sensor approach:
- **Ultrasonic Sensor**: Detects obstacles 7-20 cm away
- **IR Sensor**: Fine-tunes detection with voltage difference measurements
- **Nudging**: Micro-adjustments to avoid collisions while maintaining path

### 4. RGB Color Sensing

Advanced color detection using ratio-based algorithm:
- Shines red, green, and blue light sequentially
- Reads reflected light intensity
- Normalizes RGB values to ratios (r+g+b = 1)
- Calibrated thresholds for accurate color classification

## Configuration

### Motor Settings
```cpp
int pid_speed = 230;        // Base speed for PID control
int motorSpeed = 255;       // Maximum motor speed
#define TURNING_TIME_MS 350 // Duration for 90° turns
```

### PID Parameters
```cpp
long set_distance = 7;           // Target distance from wall (cm)
long proportion = 16;            // Proportional gain
long derivative_constant = 4;     // Derivative gain
```

### Color Calibration
```cpp
// Voltage ranges for RGB channels
float red_lowest = 3.79;
float red_range = 0.85;
float green_lowest = 3.15;
float green_range = 1.35;
float blue_lowest = 3.33;
float blue_range = 1.14;
```

**Note**: Calibrate these values based on your lighting conditions and sensor characteristics.

### Color Detection Thresholds

RGB ratios for each color (adjust based on testing):
- **White**: rRatio > 0.28 && gRatio > 0.28 && bRatio > 0.28
- **Red**: rRatio > 0.55 && gRatio < 0.18
- **Orange**: rRatio > 0.45 && gRatio < 0.3
- **Green**: rRatio < 0.8 && gRatio > 0.3 && bRatio < 0.35
- **Purple**: Complex condition for purple detection
- **Blue**: rRatio < 0.2 && bRatio > 0.4

## Setup Instructions

### Hardware Setup

1. **Connect sensors to mBot**:
   - Ultrasonic sensor → PORT_2
   - Left motor → M1
   - Right motor → M2
   - RGB LED module → A0, A1 (control)
   - Color sensor → A2 (input)
   - IR sensor → A3

2. **Verify connections**:
   - Ensure power supply is adequate
   - Check motor polarity (adjust signs in code if reversed)

### Software Setup

1. **Install Arduino IDE**:
   - Download from [arduino.cc](https://www.arduino.cc)

2. **Install mBot Library**:
   ```
   Arduino IDE → Tools → Manage Libraries → Search "Makeblock" → Install
   ```

3. **Upload Code**:
   - Open `CG111A_PROJECT.ino` in Arduino IDE
   - Select board: Arduino/Genuino Uno
   - Select appropriate COM port
   - Click Upload

### Calibration

#### Color Sensor Calibration

1. **Measure ambient light**:
   - Place sensor over calibration surface
   - Uncomment test IR code (lines 351-363)
   - Record voltage readings for each color
   - Update `red_lowest`, `green_lowest`, `blue_lowest` values

2. **Test color detection**:
   - Uncomment test code (lines 341-345)
   - Place robot over each color
   - Verify serial output matches expected colors
   - Adjust ratio thresholds in `check_direction()` if needed

#### PID Tuning

1. Start with current values (Kp=16, Kd=4)
2. Test wall-following behavior
3. Adjust:
   - **Increase Kp**: Faster response, may oscillate
   - **Decrease Kp**: Slower response, more stable
   - **Increase Kd**: Reduces overshoot
   - **Decrease Kd**: May allow oscillation

## Usage

### Main Functions

- `setup()`: Initialize sensors and motors _(Note: missing from current code)_
- `loop()`: Main control loop _(Note: commented out)_
- `convert_rgb()`: Read and process color information
- `check_direction()`: Determine action based on detected color
- `nudge()`: PID-based wall following
- `celebrate()`: Play victory song

## Code Structure

### Core Functions

| Function | Purpose |
|----------|---------|
| `moveForward()` | Drive both motors forward |
| `turnLeft()` | 90° left turn |
| `turnRight()` | 90° right turn |
| `uTurn()` | 180° turn |
| `doubleLeftTurn()` | Navigate L-shaped corners (left) |
| `doubleRightTurn()` | Navigate L-shaped corners (right) |
| `stopMotor()` | Stop all motors |
| `nudge()` | PID wall-following |
| `convert_rgb()` | Read RGB color values |
| `check_direction()` | Color-based decision making |
| `celebrate()` | Play "Happy Birthday" melody |

### Helper Functions

- `shineRed()`, `shineGreen()`, `shineBlue()`: Control RGB LED
- `onIR()`, `offIR()`: Control IR emitter
- `ir_volt()`: Calculate IR voltage difference
- `nudgeLeft()`, `nudgeRight()`: Micro-adjustments for obstacles

## Troubleshooting

**Robot doesn't move**:
- Check motor connections (M1, M2)
- Verify battery charge
- Check motor polarity (swap signs in `moveForward()` if needed)

**Colors not detected correctly**:
- Recalibrate RGB sensor values
- Ensure adequate lighting
- Check RGB LED is functioning
- Adjust ratio thresholds in `check_direction()`

**Robot crashes into walls**:
- Tune PID constants
- Verify ultrasonic sensor readings
- Adjust `set_distance` value
- Check IR sensor calibration

**Turning inaccurate**:
- Adjust `TURNING_TIME_MS` constant
- Calibrate on your specific surface
- Check for wheel slippage
- Ensure motors have equal speeds

