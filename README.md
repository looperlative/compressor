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

### For 64-bit ARM Linux

Ubuntu's own ARM cross-compiler works (tested on Ubuntu 24.04):

```sh
sudo apt install make gcc-aarch64-linux-gnu lv2-dev pkg-config
make clean
make CC=aarch64-linux-gnu-gcc
```

This replaces any PC build in `stereo_compressor.lv2/`. Copy that directory to
`~/.lv2/` on the ARM computer. Built on Ubuntu 24.04, the plugin needs glibc
2.27 or newer there.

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
