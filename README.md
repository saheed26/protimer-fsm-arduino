# ProTimer FSM

An event-driven productivity timer implemented using a Finite State Machine (FSM) architecture on Arduino.

The application is structured using modular software design principles, separating state machine logic, button handling, display management, and hardware drivers into independent components.

## Features

- Event-driven application architecture
- Finite State Machine (FSM) implementation
- Button debouncing using a dedicated state machine
- LCD user interface
- Productive time tracking
- Modular software design
- Separation of concerns
- Hardware abstraction

## State Machine

The application consists of the following states:

- IDLE
- TIME_SET
- COUNTDOWN
- PAUSE
- STAT

**Supported events:**
- INC_TIME
- DEC_TIME
- START_PAUSE
- ABRT
- TIME_TICK

State transitions are implemented using function-pointer state handlers.

### State Diagram
The state diagram is available in the `docs/` folder.  
**It was drawn using Astah UML software.**

## Software Architecture

The project is organized into independent modules:

### ProTimer State Machine
**Responsible for:**
- State management
- Event processing
- State transitions

**Files:**
- `protimer_sm.h`
- `protimer_sm.cpp`

### Buttons Module
**Responsible for:**
- Reading button inputs
- Debouncing
- Translating hardware inputs into application events

**Files:**
- `buttons.h`
- `buttons.cpp`

### Display Module
**Responsible for:**
- Displaying messages
- Displaying timer values
- Abstracting display operations from the application

**Files:**
- `display.h`
- `display.cpp`

### LCD Driver Module
**Responsible for:**
- Direct interaction with the LCD hardware

**Files:**
- `lcd.h`
- `lcd.cpp`

### Application Module
**Responsible for:**
- System initialization
- Event generation
- Event dispatching

**Files:**
- `main.cpp`
- `main.h`

## Future Improvements

- Hierarchical State Machine (HSM)
- QP Framework integration
- Timer abstraction module
- Display interface abstraction
- Host-based unit testing
- Hardware-independent simulation

## Technologies

- C/C++
- Arduino
- PlatformIO
- Event-Driven Programming
- Finite State Machines
- Embedded Systems