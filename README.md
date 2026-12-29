# Reaction Timer Game

## Project Overview

An Arduino-based reaction timer game developed using the Quad Robotics R4 Lite microcontroller for the GDSC Embedded Systems Domain Inductions at NIT Calicut.

The game measures the player's reaction time by activating an LED after a random waiting period. The player must press a push button as quickly as possible after the LED turns ON.

The system measures reaction time, tracks the best score, detects early presses and automatically starts subsequent rounds.

## Features

- Random LED activation between 3 and 7 seconds
- Reaction time measurement in milliseconds
- Best score tracking across multiple rounds
- Early-press detection and round invalidation
- Performance-based feedback
- Automatic round restarting
- Non-blocking timing using `millis()`
- Finite state machine implementation

## Hardware Components

| Component | Quantity |
|---|---:|
| Quad Robotics R4 Lite | 1 |
| Blue LED | 1 |
| 1 kΩ resistor | 1 |
| Momentary push button | 1 |
| Breadboard | 1 |
| Jumper wires | As required |
| USB cable | 1 |

## Pin Configuration

| Component | Microcontroller pin |
|---|---|
| LED through 1 kΩ resistor | D8 |
| Push button | D2 |
| Common ground | GND |

The push button uses the internal pull-up resistor through `INPUT_PULLUP`. Therefore, the button input is HIGH when released and LOW when pressed.

## Working Principle

1. The system waits for the button to remain released for two seconds.
2. A random waiting duration between 3000 and 7000 milliseconds is generated.
3. The LED turns ON after the waiting period.
4. The player presses the button in response to the LED.
5. The reaction time is calculated using the difference between the button press timestamp and LED activation timestamp.
6. The reaction time, performance feedback and best score are displayed on the Serial Monitor.
7. If the player presses the button before the LED turns ON, the round is invalidated.
8. After the button is released continuously for two seconds, a new round begins automatically.

## Finite State Machine

The program uses four states to control the game.

| State | Function |
|---|---|
| 0 | Wait for random LED activation and detect early presses |
| 1 | Measure reaction time and update the best score |
| 2 | Wait for button release |
| 3 | Wait for two seconds before restarting |

The state machine prevents multiple scores from being recorded during a single button press and manages the transitions between successive rounds.

## Performance Feedback

| Reaction time | Feedback |
|---|---|
| Below 250 ms | Excellent |
| 250–500 ms | Good |
| Above 500 ms | Try Again |

## Hardware Implementation

### Complete Hardware Setup

![Hardware Setup](images/hardware_setup.jpeg)

### Circuit Connections

![Circuit Connections](images/circuit_connection.jpeg)

### LED Activation

![LED Output](images/led_on.jpeg)

### Circuit Schematic

![Circuit Schematic](images/circuit_schematic.png)

The circuit schematic was created using LTspice for hardware documentation. The voltage-controlled switch symbol represents the physical momentary push button and is used for illustration only.

## Testing and Results

The project was implemented and tested on physical hardware.

The following results were recorded during testing:

| Round | Reaction time | Feedback | Best score |
|---|---|---|---|
| 1 | 1059 ms | Try Again | 1059 ms |
| 2 | Invalid | Too early | 1059 ms |
| 3 | 345 ms | Good | 345 ms |
| 4 | 267 ms | Good | 267 ms |

The recorded results demonstrate reaction time measurement, early-press detection, performance feedback, automatic restarting and best score updates.

### Serial Monitor Output

![Serial Monitor Output](images/serial_output.jpeg)

## How to Run

1. Open `Reaction_Timer_Game.ino` in Arduino IDE.
2. Connect the microcontroller using a USB cable.
3. Select the appropriate board and COM port.
4. Upload the program.
5. Open the Serial Monitor at 9600 baud.
6. Wait for the LED to turn ON and press the button as quickly as possible.
7. Release the button to allow the next round to begin.

## Embedded Systems Concepts Used

- GPIO configuration
- Digital input and output
- Internal pull-up resistors
- Pseudorandom number generation
- Non-blocking timing
- Finite state machines
- Modular programming
- Serial communication
- Runtime data storage

## Limitations

The best score is stored in RAM and is lost when the microcontroller is reset. The program uses immediate button detection to avoid introducing a fixed debounce delay into reaction time measurements. Brief electrical noise may still cause false detections.

## Development Environment

- Arduino IDE
- Arduino C/C++
- Quad Robotics R4 Lite
- LTspice for circuit documentation
