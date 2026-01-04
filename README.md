# Embedded Media Center (LPC1768)

This project is a small embedded media center built in C on the ARM LPC1768 (MCB1700) development board. It combines multiple embedded features into a single, menu-driven system that runs entirely on real hardware.

The goal was to integrate graphics, input handling, timing, USB communication, and game logic into one reliable embedded application.

## Features
- LCD-based graphical menu interface  
- Joystick-controlled navigation  
- Photo gallery displaying bitmap images  
- USB audio streaming from a host PC  
- Interactive Snake game with real-time input and animation  

## Technical Overview
- **Platform:** ARM Cortex-M3 (LPC1768 / MCB1700)  
- **Language:** C  
- **Tools:** Keil µVision, CMSIS  
- **Peripherals:** LCD, joystick, GPIO, USB audio  
- **Concepts:** hardware–software integration, state machines, SysTick timing, interrupt-driven I/O  

## Design Notes
- Implemented as modular firmware with clean state transitions between modes  
- Designed to handle repeated mode switching without resets or freezes  
- Tested directly on hardware under real-time constraints  

## Demo
▶️ Demo video: https://youtu.be/6FgThtAuIrs

## Author
**Hashim Babar**  
Computer Engineering (BEng, Co-Op)  
Toronto Metropolitan University  
