# Line Follower Robot

An autonomous line-following robot developed using an **ATmega328P microcontroller**, programmed in C using AVR low-level register access.

The robot follows a track using five infrared sensors and controls two DC motors through PWM signals, adjusting their speeds according to the detected track position.

## Features

- **Five-sensor infrared detection:** Reads the track position through digital sensor inputs.
- **Adaptive motor control:** Adjusts the speed of each motor independently to perform straight movement and different turning maneuvers.
- **PWM generation:** Uses the ATmega328P hardware timers to generate motor control signals.
- **Track polarity detection:** Automatically detects whether the track has a black or white background.
- **Safety behavior:** Stops the motors if the track is not detected for two consecutive seconds.
- **Startup delay:** Implements a five-second delay before starting the robot.

## Hardware

- ATmega328P microcontroller
- Five infrared reflective sensors
- Two DC motors
- Motor driver module
- Robot chassis and power supply

## Software

The firmware was written in **C**, using AVR register-level programming through `<avr/io.h>`.

The main control routine continuously reads the sensor inputs and compares their patterns against predefined configurations. Based on the detected pattern, it adjusts the PWM duty cycle of each motor to correct the robot's trajectory.

The implementation uses:
- **Timer0:** Hardware PWM generation for motor speed control.
- **Timer1:** Timing routines for startup delay and track-loss detection.
- **GPIO:** Digital acquisition of infrared sensor signals and motor driver control.

## Control Strategy

The navigation algorithm uses a rule-based approach rather than a PID controller.

Different sensor combinations are associated with specific movement commands:

- Straight movement
- Gentle left and right turns
- Sharp left and right turns

Motor speeds are independently adjusted for each maneuver, allowing the robot to follow straight sections and negotiate curves.


```

## Development Context

Developed as part of the Microprocessor Laboratory coursework at the **University of Buenos Aires (FIUBA)**, 2023.