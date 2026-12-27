# LV2 Stereo Compressor

A stereo dynamics compressor implemented as an LV2 plugin.

## Features
- Stereo compression with threshold, ratio, attack, and release controls
- Input/output gain controls
- Gain reduction metering

## Building

Requirements:
- GCC or compatible C compiler
- LV2 development headers
- pkg-config

```bash
make
```

## Installation

Install the plugin to your LV2 plugins directory:
```bash
make install
```

## Status

Experimental. A plain LV2 plugin for Linux, not built for the LoopPad.

## License

Copyright (C) 2025 Robert Amstadt

This program is free software: you can redistribute it and/or modify it under
the terms of version 3 of the GNU General Public License, as published by the
Free Software Foundation. It comes with NO WARRANTY. See [LICENSE](LICENSE).
