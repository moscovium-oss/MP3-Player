# Hardware Documentation

## Overview

The portable MP3 player is built around the ESP32-S3 microcontroller, with external peripherals for audio processing, music storage, graphical display, and physical user input.

The project will initially be developed using a solderless breadboard before transitioning to a soldered perfboard prototype.

## 1. Electronic Components

| Component | Purpose | Status |
|---|---|---|
| ESP32-S3 DevKitC-1 | Primary microcontroller | Owned |
| ES8388 Audio Codec Module | Audio conversion and output | Ordered |
| ILI9341 TFT Display | Graphical user interface | Owned |
| SanDisk Ultra 32 GB microSD Card | Local music storage | Ordered |
| 6×6×5 mm Tactile Buttons | Physical user input | Owned |
| Resistor Assortment (1 Ω–1 MΩ) | Circuit design and prototyping | Owned |

## 2. Prototyping Materials

| Component | Purpose | Status |
|---|---|---|
| 830-point Breadboard | Solderless circuit prototyping | Owned |
| Male-to-Male Jumper Wires | Breadboard connections | Owned |
| Male-to-Female Jumper Wires | Peripheral connections | Owned |
| Female-to-Female Jumper Wires | Module interconnections | Owned |
| 54-piece Double-sided Perfboard Kit | Soldered circuit assembly | Ordered |
| 22 AWG Solid-core Wire Assortment | Custom circuit wiring | Ordered |
| USB-A Male to 4-pin Terminal Adapter | USB power and signal access | Ordered |

## 3. Assembly Equipment

| Equipment | Purpose | Status |
|---|---|---|
| Fanttik Soldering Pen | Soldering and circuit assembly | Owned |
| Cleaning Sponges | Soldering tip maintenance | Owned |
| Desoldering Wick | Solder removal and rework | Ordered |
| Lead-free Solder | Permanent electrical connections | Ordered |
| Brass Tip Cleaner | Soldering tip maintenance | Ordered |
| Soldering Mat/Pad | Work surface protection | Ordered |
| ValueMax Wire Stripper | Wire preparation | Ordered |

## 4. Hardware Architecture

### ES8388 Audio Codec

Responsible for converting digital audio signals into analog audio signals for headphone playback.

- **Digital audio interface:** I2S
- **Configuration interface:** I2C
- **Audio output:** Integrated headphone jack (pending verification upon delivery)
- **Status:** Ordered

### ES8388 Audio Codec

Responsible for converting digital audio signals into analog audio signals. The planned communication interfaces are I2S for digital audio and I2C for codec configuration.

### ILI9341 TFT Display

Responsible for displaying the music library, playback information, navigation menus, settings, and customizable visual themes.

### microSD Card

Provides removable local storage for music files. The card interface and file system implementation remain to be finalized.

### Tactile Buttons

Provide physical input for menu navigation, selection, playback controls, and volume adjustment.

## 5. Communication Interfaces

| Peripheral | Planned Interface | GPIO Assignment |
|---|---|---|
| ILI9341 Display | SPI | TBD |
| ES8388 Audio Data | I2S | TBD |
| ES8388 Configuration | I2C | TBD |
| microSD Storage | TBD | TBD |
| Tactile Buttons | GPIO | TBD |

## 6. Power Distribution

The ESP32-S3 board is currently powered through USB during development.

An investigation into unexpectedly low voltage readings at the 5Vin pin identified the board's IN-OUT jumper configuration as an important power distribution consideration.

Peripheral voltage requirements and total system power consumption will be verified before full hardware integration.

The final portable power supply configuration still remains under development.

See the [Development Log](development-log.md) for additional troubleshooting details.

## 7. Hardware Development Stages

*Objects marked with an asterisk are complete.*

- Verify individual component operation
- Verify peripheral supply voltages
- Test display communication
- Test physical button inputs
- Test microSD communication
- Test audio codec communication
- Integrate peripherals on breadboard
- Measure system power consumption
- Transition to soldered perfboard
- Integrate portable power supply
- Assemble final enclosure
- Perform system-level hardware testing

## 8. Hardware Photos

### Microcontroller

![ESP32-S3](../assets/photos/esp32s3.jpg)

### Display

![ILI9341-backside](../assets/photos/ili9341-backside.jpg)
 *ILI9341 Display Backside*

![ILI9341-front](../assets/photos/ili9341-front.jpg)
 *ILI9341 Display Front*
### Breadboard Prototype

<!-- ![Breadboard Prototype](../assets/photos/breadboard.jpg) -->

### Soldered Prototype

<!-- ![Perfboard Prototype](../assets/photos/perfboard.jpg) -->

## 9. Wiring Diagrams

Wiring diagrams will be added as peripheral connections and GPIO assignments are finalized.

<!-- ![System Wiring Diagram](../assets/diagrams/system-wiring.png) -->

## 10. Hardware References

Component datasheets, manufacturer documentation, pinout diagrams, and other technical references will be added throughout development.