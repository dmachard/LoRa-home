# Development Environment & USB Detection Guide

Shared toolchain setup and USB troubleshooting for both firmwares in this repository.

---

## 1. Install `arduino-cli` & ESP32 Core

Install `arduino-cli` globally into `~/.local/bin` (ensure `~/.local/bin` is in your `PATH`):

```bash
curl -fsSL https://raw.githubusercontent.com/arduino/arduino-cli/master/install.sh | BINDIR=~/.local/bin sh
```

Install the ESP32 platform core:

```bash
arduino-cli core update-index
arduino-cli core install esp32:esp32
```

---

## 2. Detecting the Board over USB

Connect the board, then list detected serial ports:

```bash
arduino-cli board list
```

For ESP32-C3 / ESP32-C6 native USB-CDC interfaces, expect a port such as `/dev/ttyACM0` (`Espressif USB JTAG/serial debug unit`, VID `0x303A`, PID `0x1001`).

To verify Linux sees the USB device even if no serial port appears:

```bash
lsusb | grep -i espressif
```

If you get `Permission denied` on `/dev/ttyACM0`:

```bash
sudo chmod 666 /dev/ttyACM0
```

---

## 3. Build, Flash & Firmware-Specific Libraries

- **Gateway (`lora-gw`, ESP32-C6)**: [`lora-gw/README.md`](lora-gw/README.md) (libraries, `make` build/flash with `PartitionScheme=min_spiffs` for 1.9 MB APP / OTA, BLE provisioning, Wi-Fi OTA).
- **Client Node (`lora-node`, ESP32-C3)**: [`lora-node/README.md`](lora-node/README.md) (libraries, wiring, `config.local.h`, `make` build/flash with `CDCOnBoot=cdc`, Deep Sleep flashing, SCD41 calibration).
