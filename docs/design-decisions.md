# Engineering Design Decisions

This document records the technical decisions, design considerations, and engineering trade-offs made throughout the development of the portable MP3 player.

## 001 — Microcontroller Selection

**Decision:** ESP32-S3 DevKitC-1

**Rationale:**
- Suitable processing capabilities for embedded audio and graphical interfaces.
- Support for multiple peripheral communication protocols.
- Compatibility with PlatformIO and C++.
- Provides opportunities to develop practical embedded firmware skills.

**Trade-offs:**
- Greater firmware complexity compared to dedicated MP3 playback modules.
- Power consumption must be evaluated for portable operation.

## 002 — External Audio Codec

**Decision:** ES8388 Audio Codec Module

**Rationale:**
- Provides digital-to-analog audio conversion.
- Supports I2S digital audio communication.
- Allows the microcontroller to manage music playback through an external audio peripheral.
- Expected to provide an integrated headphone output.

**Trade-offs:**
- Requires additional wiring and codec configuration.
- Increases hardware and firmware integration complexity.

## 003 — Display Selection

**Decision:** ILI9341 TFT Display

**Rationale:**
- Supports graphical menus and customizable interfaces.
- Provides sufficient graphical capabilities for music library navigation and playback information.

**Trade-offs:**
- Increases system power consumption.
- Requires display communication and rendering logic.

## 004 — Physical User Controls

**Decision:** Tactile push buttons

**Rationale:**
- Provides physical feedback during navigation.
- Allows operation without relying on touchscreen controls.
- Supports a traditional portable music player experience.

**Trade-offs:**
- Requires GPIO allocation.
- Requires button debouncing and input handling.

## 005 — Local Music Storage

**Decision:** 32 GB microSD card

**Rationale:**
- Provides removable music storage.
- Allows users to manage music independently of internet connectivity.
- Offers greater storage capacity than relying solely on internal microcontroller flash memory.

**Trade-offs:**
- Requires file system management.
- Requires a compatible microSD interface.

## 006 — Removal of Real-Time Clock

**Decision:** Remove the DS3231 real-time clock from the project design.

**Rationale:**
- Reduces unnecessary hardware and firmware complexity.
- Maintains focus on music playback.
- Eliminates the need for time-based interface functionality.

**Trade-offs:**
- No dedicated clock functionality.
- No automatic time-based theme switching.

## 007 — Manual Theme Selection

**Decision:** Retain manually selectable interface themes.

**Planned themes:**
- Blue
- Black
- Digital Rain
- ASCII Art

**Rationale:**
- Provides user customization without requiring additional hardware.
- Maintains a clear separation between music playback and interface preferences.

**Trade-offs:**
- Requires additional rendering and settings management logic.
- The more complex themes could increase battery consumption rate for the portable version.

## 008 — Prototyping Strategy

**Decision:** Begin with breadboard prototyping before transitioning to soldered perfboard.

**Rationale:**
- Allows hardware configurations to be modified during development.
- Simplifies component testing and troubleshooting.
- Reduces the risk of permanent wiring errors.

**Trade-offs:**
- Breadboard connections may be unreliable during extended testing.
- Perfboard assembly requires additional soldering and wiring preparation.

## 009 — Development Environment

**Decision:** C++, PlatformIO, VS Code, and Wokwi.

**Rationale:**
- Supports modular embedded firmware development.
- Provides access to embedded development libraries and tools.
- Allows supported hardware configurations to be simulated before physical integration.

**Trade-offs:**
- Simulation cannot fully reproduce physical hardware behavior.
- Physical testing is still necessary.

## 010 — Automated Repository Synchronization

**Decision:** Use Git subtree and GitHub Actions to maintain a dedicated project repository.

**Rationale:**
- Preserves project-specific development history.
- Separates the professional project repository from unrelated programming projects.
- Eliminates the need to manually synchronize repositories.

**Trade-offs:**
- Requires authentication and workflow maintenance.
- Requires periodic access token renewal.
- Direct changes to the synchronized repository may cause history conflicts.

---

## Future Design Decisions

The following decisions remain open:

- Battery selection
- Charging and protection circuitry
- Power distribution
- GPIO allocation
- Audio decoding implementation
- microSD communication interface
- Enclosure design
- Final physical dimensions
- Wifi file transfer
- Wireless communication (takes advantage of the wifi built into this thing)
### Reset Cursor on Back (Proposed)

- Add a configurable navigation preference.
- Enabled: Reset the selection to the first item when returning
  to a parent menu.
- Disabled: Restore the parent's previously selected item.
- Default behavior: Disabled.
- Requires per-screen selection storage or a navigation stack.
- Status: Proposed, not implemented.

### Custom Font Selection (Proposed)

- Allow users to change the display font through the Settings menu.
- Potential font options:
  - Default
  - Pixel/Retro
  - Monospace
  - Modern
- Apply the selected font throughout the user interface.
- Save the selected font across device restarts.
- Account for different character sizes, spacing, and text alignment.
- Status: Proposed, not implemented.