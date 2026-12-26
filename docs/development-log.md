# Development Log

This document tracks the development of the ESP32-S3 portable MP3 player, including technical milestones, engineering decisions, challenges, and testing results.

## Initial Project Planning

### Objectives

- Develop a standalone portable music player.
- Gain practical experience in embedded systems and firmware development.
- Integrate physical hardware with C++ firmware.
- Develop a customizable embedded user interface.

### Design Decisions

- Selected the ESP32-S3 as the primary microcontroller.
- Selected PlatformIO as the development environment.
- Used Wokwi for virtual hardware simulation.
- Prioritized music playback and interface customization.
- Originally had automatic day/night theme switching but removed to reduce unnecessary complexity.
- Retained manually selectable visual themes.

## November 28-29, 2026 - Hardware Power Supply Troubleshooting

### Objective
Verify the ESP32's power supply to see why the ILI9341 display would turn on briefly before shutting off.

### Issue Encountered
The ILI9341 display would have the backlight turn on for half of a second, then turn off. After measuring with my Crenova MS8233D multimeter, I found that the voltage readings required to fully power on the display were abnormally low considering the "5Vin" pin.

### Measurements
| Measurement | Expected | Measured |
|---|---:|---:|
| 5Vin — Initial measurement | 5 V | 2.270 V |
| 5Vin — Second measurement | 5 V | 2.108 V |
| 3V3 | 3.3 V | 3.303 V |

### Troubleshooting process
- Measured the voltage using using a digital multimeter
- Repeated measurements to ensure accuracy
- Tested both USB-C ports (USB and COM)
- Tested the 5Vin pin without any external load
- Verified that the 3.3V power supply pin was correctly reading 3.3V
- Looked into the board's power distribution configuration
- Contacted ShillehTek (where I bought the ESP32-S3) for clarification on the board's power circuitry

### Root Cause
After contacting ShillehTek via email, they confirmed with me that the board's IN-OUT jumper determines the behavior of the power on the 5Vin pin. When the jumper is open, the pin functions as a power input instead of a USB-powered input.

Bridging the jumper connects the pin to the USB-powered supply rail, though the resulting voltage may be slightly below 5V due to electrical losses.

### Lessons Learned
- Pin labels don't specifically name whether a pin functions as a power output or input
- Verify hardware-specific power configs before connecting peripherals
- Use repeated instances of measurements to ensure that what I'm recording is actually right
- Contact the manufacturer for any questions regarding these types of things before I go and permanently alter the board by soldering the bridge
- Verify supply voltages before integrating other components

### Resolution status
The cause of the problem was confirmed via talking to the customer support of the manufacturer. 

*Addendum - 12/25/26:*

*Succesfully managed to mitigate the issue via new hardware and resources. See Dec 25 note for more details.*

### Technical Skills Demonstrated
- Digital Multimeter operation
- DC voltage measurement
- Hardware troubleshooting
- Microcontroller power distribution
- Electrical fault isolation
- Manufacturer technical support communication

### Supporting Images

![IN-OUT bridge jumper](/assets/photos/esp32-in-out-jumper.jpg)
*The IN-OUT jumper must be bridged to enable USB-derived power output through the 5Vin pin. As you can see, it's open.*
## December 21, 2026 — Repository Infrastructure

### Accomplishments

- Created a dedicated MP3 player repository.
- Extracted project-specific commit history using Git subtree.
- Configured automatic repository synchronization using GitHub Actions.
- Configured cross-repository authentication using a fine-grained personal access token and GitHub Actions secrets.
- Successfully executed the initial synchronization workflow.

### Technical Concepts

- Git subtree
- Git remotes
- GitHub Actions
- YAML workflow configuration
- Authentication and access permissions
- Automated repository synchronization

## December 22, 2026 — Project Documentation

### Accomplishments

- Created the professional project README.
- Established a dedicated documentation structure.
- Created the development log.
- Defined a development roadmap.

### Next Steps

- Document hardware components and specifications.
- Review current firmware implementation.
- Document hardware and software architecture.
- Continue firmware development and testing.

## December 25, 2026 - Hardware testing

### Objectives
- Test new hardware that just came in.
- Connect the display to the ESP32 to see if it can communicate and supply voltage now.
### Accomplishments

- Multimeter showed ~5.25V unloaded on the 5V USB-A breakout. The voltage from the multimeter keeps jumping from a range of 5.2 to 5.25, which is unusually high.
- Previous multimeter reading was for an outlet splitter that I have, measured 5.008V on a USB-A port on my PC, I'll be using this from now on.
- Connected TFT display with ESP32 using jumper wires and succesfully verified that the display worked by showing a blank blue screen.

### Next steps

- Physical button integration and menu display graphics.

### Supporting Images
![TFT display success](/assets/photos/dec25-tft-display-success.jpg)
Display working using the following connections:

| ILI9341 Pin | Connection |
|-------------|------------|
| VCC         | Breadboard positive rail (5V) |
| GND         | Breadboard negative rail |
| CS          | ESP32 GPIO 8 |
| RESET       | ESP32 GPIO 10 |
| DC          | ESP32 GPIO 9 |
| SDI (MOSI)  | ESP32 GPIO 11 |
| SCK         | ESP32 GPIO 12 |
| LED         | ESP32 3V3 |

Additional power supported by these connections:

| USB-A Breakout | Breadboard |
|----------------|------------|
| V (5V)         | Positive (+) rail |
| G (GND)        | Negative (-) rail |
| D-             | Not connected |
| D+             | Not connected |

## December 25, 2026 - Button and menu implemenation

### Accomplishments
- Succesfully implemented down, up and select buttons.
- Tested and verified using extra lines and test objects in the menu screen.
- Read voltage with load for recording. Multimeter reads 4.913V with load from GND to (+) Power Rail on the breadboard.
- Load includes 3 buttons, ILI9341 display, and ESP32.
### Next steps
- Implement full menu navigation.
- Implement "Back" button.
### Supporting Images
![Dec 25 Prototype](/assets/photos/dec25-ili9341-esp32-button-load.jpg)
*December 25, 2026 Prototype*