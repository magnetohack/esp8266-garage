#!/usr/bin/env bash
#
# build.sh — Build (and optionally flash) the garage door opener firmware.
#
# Usage:
#   ./build.sh              # compile only
#   ./build.sh flash        # compile and upload to board
#   ./build.sh monitor      # open serial monitor (115200 baud)
#   ./build.sh clean        # clean build artifacts
#
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"

# Find pio: check PATH first, then PlatformIO's default venv
if ! command -v pio &>/dev/null; then
    if [ -x "$HOME/.platformio/penv/bin/pio" ]; then
        export PATH="$HOME/.platformio/penv/bin:$PATH"
    else
        echo "ERROR: PlatformIO (pio) not found. Install with: pip install platformio"
        exit 1
    fi
fi

case "${1:-build}" in
    build)
        echo "==> Building firmware..."
        pio run -d "$SCRIPT_DIR"
        echo "==> Build complete."
        echo "    Firmware: $SCRIPT_DIR/.pio/build/nodemcuv2/firmware.bin"
        ;;
    flash|upload)
        echo "==> Building and uploading firmware..."
        pio run -d "$SCRIPT_DIR" -t upload
        ;;
    monitor)
        echo "==> Opening serial monitor (115200 baud)..."
        pio device monitor -d "$SCRIPT_DIR"
        ;;
    clean)
        echo "==> Cleaning build artifacts..."
        pio run -d "$SCRIPT_DIR" -t clean
        ;;
    *)
        echo "Usage: $0 {build|flash|monitor|clean}"
        exit 1
        ;;
esac
