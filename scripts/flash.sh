#!/usr/bin/env bash
# Copy the built UF2 onto a Pico mounted in BOOTSEL mode.
set -e
UF2="build/pemsy.uf2"
MOUNT="$(ls -d /media/*/RPI-RP2 2>/dev/null | head -n1)"
if [ -z "$MOUNT" ]; then
    echo "RPI-RP2 not found. Hold BOOTSEL while plugging in the Pico."
    exit 1
fi
cp "$UF2" "$MOUNT/"
echo "Flashed $UF2 to $MOUNT"
