# Future Feature Ideas

This document contains potential features and experimental concepts for future development. Inclusion in this document does not indicate a commitment to implementation.

## Audio and Playback

*Objects marked with an asterisk have been implemented.*

- Shuffle playback
- Repeat playback modes
- Custom playlists
- Favorite songs
- Recently played songs
- Playback resume
- Playback queue management
- Equalizer presets
- Additional audio format support
- Gapless playback
- Crossfade

## User Interface

- Real-time frequency spectrum visualizer
- Album artwork display
- Custom themes loaded from microSD storage
- Adjustable display brightness
- Custom button mappings
- Screen animations and transitions

## Connectivity

- Wi-Fi music file transfer

## Embedded Systems
- Memory and resource monitoring
- Automatic display sleep
- Power-saving modes
- Persistent user preferences
- Performance benchmarking

## Future Hardware Improvements

- Battery level monitoring
- Battery charging status indicator
- Custom PCB
- Custom enclosure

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