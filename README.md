# Tanmatsu NoFrendo NES emulator

## Introduction

NES emulator for the Konsool / Tanmatsu device.

## Playing

Put `.nes` ROMs on the SD card or on the internal storage, and pick one in the file browser.

| Key | NES |
|---|---|
| Arrow keys | D-pad |
| `/`, right shift | Up + left, up + right |
| Left shift | A |
| Z | B |
| F1, F2 | Select, start |
| F6 (purple diamond) | Pause screen |
| F5 | Back to the file browser |
| Volume keys | Volume. Hold Fn for the display brightness. |

The volume and the brightness are saved.

A USB gamepad on the USB-C port works too, in the file browser and in the game. The d-pad and the left stick are the D-pad, the face and shoulder buttons are A and B, and home opens the pause screen.

### NTSC and PAL

A PAL ROM runs at 50 Hz with the PAL CPU and sound timing, other ROMs at 60 Hz (NTSC). A ROM is PAL when its NES 2.0 or iNES header says so, or when its file name has `(E)`, `(Europe)` or `(PAL)`. To switch the region of a game, press A (left shift) in the pause screen. The app remembers the choice for that ROM.

## Building and installing

Building needs ESP-IDF v6.0.2: set its path in `.IDF_PATH`, and the tools path in `.IDF_TOOLS_PATH`, or run `make sdk`.

```sh
make build       # build/tanmatsu/nofrendo.bin
make badgelink   # get the badgelink tools, once
make install     # upload to the badge over USB, with the launcher running
make run
```

## ESP32_nesemu license

Code in this repository is Copyright (C) 2016 Espressif Systems, licensed under the Apache License 2.0 as described in the file LICENSE. Code in the components/nofrendo is Copyright (c) 1998-2000 Matthew Conte (matt@conte.com) and licensed under the GPLv2.
Any changes in this repository are otherwise presented to you copyright myself and licensed under the same Apache 2.0 license as the Espressif Systems repository.

## Tanmatsu adaptation license 

Copyright 2025 Nicolai Electronics
Copyright 2025 Ranzbak Badge.Team

See licenses above, GPLv2
