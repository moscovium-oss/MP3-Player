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

### Technical Skills Demonstrated
- Digital Multimeter operation
- DC voltage measurement
- Hardware troubleshooting
- Microcontroller power distribution
- Electrical fault isolation\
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