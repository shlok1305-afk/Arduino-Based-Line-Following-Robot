# Arduino Based Autonomous Line Following Robot

## Project Overview

An Arduino Uno-based autonomous robotic vehicle designed to detect and follow a predefined black track on a white surface using infrared sensors.

The project focuses on real-time sensor feedback, autonomous navigation, motor control and hardware-software integration, with an emphasis on controlled movement and path-tracking accuracy.

## Key Features

- Fully autonomous line-following operation
- Dual infrared sensor integration
- Real-time sensor-based decision-making
- Independent motor control
- Automatic directional correction
- Navigation along curved tracks
- Compact and lightweight robotic chassis

## Hardware Components

| Component | Quantity | Function |
|---|---:|---|
| Arduino Uno | 1 | Main microcontroller |
| IR Sensor Module | 2 | Line detection |
| L298N Motor Driver | 1 | Motor control |
| BO Geared DC Motor | 2 | Vehicle movement |
| Wheels | 2 | Locomotion |
| Rechargeable Battery Pack | 1 | Power supply |
| Breadboard | 1 | Circuit interconnection |
| Jumper Wires | As required | Electrical connections |
| Robotic Chassis | 1 | Mechanical structure |

## Software and Technologies

- Embedded C/C++
- Arduino IDE (reference implementation)
- GPIO interfacing
- Infrared sensing
- Differential drive control
- Feedback-based navigation

## System Architecture

```mermaid
flowchart TD
    A[Black Line Track] --> B[IR Sensor Modules]
    B --> C[Arduino Uno]
    C --> D[Decision and Control Logic]
    D --> E[L298N Motor Driver]
    E --> F[Left DC Motor]
    E --> G[Right DC Motor]
    F --> H[Vehicle Movement]
    G --> H
    H --> B
    I[Battery Pack] -.-> C
    I -.-> E
```

## Working Principle

1. The infrared sensors detect the contrast between the black track and the white surface.
2. The Arduino Uno processes the sensor inputs.
3. The control logic determines the required direction of movement.
4. The L298N motor driver independently controls the left and right motors.
5. The robot automatically adjusts its direction to remain aligned with the track.
6. This process repeats continuously during autonomous operation.

## Engineering Design Considerations

The robot uses BO geared DC motors to prioritise controlled movement over maximum speed.

For line-following applications, slower and controlled movement can provide more opportunity for sensor-based directional corrections, particularly while navigating curved tracks.

The project emphasises:

- Path-tracking accuracy
- Stable vehicle movement
- Responsive directional correction
- Mechanical simplicity
- Cost-effective hardware integration
- Autonomous navigation

## Project Demonstration

The physical prototype was demonstrated on a curved black track to showcase its autonomous line-following functionality.

## Source Code

The original firmware is no longer available.

The reconstructed Arduino firmware included in this repository is intended to demonstrate the sensor-based navigation and motor control principles of the original project.

The reconstructed implementation has not been validated on the original hardware.

## Learning Outcomes

- Microcontroller programming
- Digital sensor interfacing
- Motor driver integration
- Autonomous robotic navigation
- Embedded control logic
- Hardware assembly and testing

## Future Improvements

- PID-based line-following control
- Multi-sensor array integration
- Automatic sensor calibration
- Adaptive motor speed control
- Improved sharp-turn handling
- Quantitative performance testing

## Project Status

Physical prototype developed and demonstrated.

## Developer

Shlok Shukla

B.Tech Electronics and Communication Engineering

Interests: Embedded Systems, Robotics and IoT

## Project Gallery

### Completed Robotic Prototype

<img src="line-following-prototype.jpg" width="450" alt="Line following robot prototype">

*Completed Arduino Uno-based autonomous line-following robot.*

### Hardware Integration

<img src="hardware-integration.jpg" width="450" alt="Hardware integration">

*Arduino Uno, L298N motor driver, geared DC motors, battery pack and IR sensor integration.*

### Autonomous Track Navigation

<img src="autonomous-track-navigation.jpg" width="450" alt="Autonomous track navigation">

*Sensor-based navigation and automatic directional correction along a curved track.*

All images are original frames extracted from the physical prototype demonstration video.

## Demonstration Video

https://github.com/user-attachments/assets/a47d8783-4116-430f-a6e3-f1922e0ecc08

The following demonstration showcases the autonomous line-following robot navigating a curved track using real-time infrared sensor feedback and independent motor control.
