## Car Dashboard User Interface with Qt & STM32

- This project implemented a part of the Car Control User Interface application, which is the Car Dashboard Interface, utilizing Qt, STM32 IDE and Maya 3D software as well as external hardware aids


## Features

- Front-end side (Qt & Maya 3D):
	+ Simulate & display typical car signals such as: light beam, seatbelt, car battery, car speed, in-car temperature warning, gear modes
	+ Display an infinitely rotating 3D model of a typical Honda E car combining Maya 3D software, which can be toggled between rotating & non-rotating by on-click mouse signal
- Back-end side (STM32 IDE):
	+ Calculate in real-time the voltage level of actual physical Lithium battery (with the aid from MAX17048 chip) and send this data to Qt (via UART) for display
	+ Detect, receive signals from external physical buttons, rotary encoder and LM35 temperature sensor and send this data to Qt (via UART) for display
	+ Physical buttons, rotary encoder and LM35 also control/toggle physical LEDs (via STM32 IDE) to simulate on-car signals
- STM32F103C8T6, UART USB, MAX17048 and other physical components are soldered and wired together on a compact PCB board for more convenient usage


## Hardware Requirements

- STM32F103C8T6 board
- UART USB module
- MAX17048 module
- Lithium rechargeable battery (at least 1)
- DC motor
- Rotary encoder
- 7 LEDs (preferrably different colors)
- 2-level switch (for seatbelt signal)
- 3-level switch (for light beam signal)
- LM35 temperature sensor


## Usage

- Plug both STM32F103C8T6 and UART USB module onto computer and run both Qt and STM32 IDE codes
- Connect the Lithium battery to MAX17048 module (soldering optionally required)
- When the Qt api is loaded successfully, start twitching all the different external physical buttons and rotary encoder to see the digital display on Qt change accordingly
- Hold and release the LM35 chip's pins to see the in-car temperature warning signal on Qt api toggle accordingly
- Click on the 3D car model to either make it spin or stop spinning


## Video Reel

https://drive.google.com/file/d/1pRJgn3kGlBKxbkqDXrPAF2UcfzNefxvL/view?usp=drive_link


## Author

Khuong Le