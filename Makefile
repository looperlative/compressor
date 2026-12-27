# Copyright (C) 2025 Robert Amstadt
# SPDX-License-Identifier: GPL-3.0-only

CC = gcc
CFLAGS = -Wall -Wextra -fPIC -shared -fvisibility=hidden
LDFLAGS = -lm
LV2_CFLAGS = `pkg-config --cflags lv2`

TARGET = stereo_compressor
BUNDLE = $(TARGET).lv2
INSTALL_DIR = ~/.lv2

all: $(BUNDLE)

$(BUNDLE): $(TARGET).so manifest.ttl compressor.ttl
	mkdir -p $(BUNDLE)
	cp $^ $(BUNDLE)/

$(TARGET).so: src/compressor.c
	$(CC) $< $(CFLAGS) $(LV2_CFLAGS) $(LDFLAGS) -o $@

manifest.ttl: ttl/manifest.ttl
	sed "s/@LIB_EXT@/.so/" $< > $@

compressor.ttl: ttl/compressor.ttl
	cp $< $@

install: $(BUNDLE)
	mkdir -p $(INSTALL_DIR)
	cp -r $(BUNDLE) $(INSTALL_DIR)/

clean:
	rm -rf $(TARGET).so manifest.ttl compressor.ttl $(BUNDLE)

.PHONY: all install clean
