# Configurable Client Node (ESP32-C3 & SX1262) — USB Configuration & Wiring Guide

This directory contains the firmware for the **Configurable LoRa Client Node** based on an **ESP32-C3** microcontroller and an **SX1262** radio.

All node and radio settings are defined in [`config.h`](config.h). To change them, edit that file, recompile the firmware, and upload it over USB. The node does not use BLE or store configuration in NVM.

---

## Boot and configuration workflow

```mermaid
stateDiagram-v2
    [*] --> Boot
    Boot --> Apply_Config : Read values compiled from config.h
    Apply_Config --> LoRa_Mode : Initialize SX1262
    LoRa_Mode --> LoRa_Mode : Read sensors, encrypt, transmit
```

Each configuration change requires a new compile and USB upload. Use the serial monitor over USB at 115200 baud to read startup and sensor logs.

---

## 🛠️ 1. Wiring Diagrams

### 1.1 SX1262 LoRa Module Connection
Connect the SPI and interrupt pins of your SX1262 module to the hardware interface of the ESP32-C3:

#### SX1262 Pinout (Recommended for 433 / 868 / 915 MHz)
| LoRa Module Pin | ESP32-C3 Pin | Definition in Code | Description |
|:---|:---|:---|:---|
| **VCC** | `3V3` | - | 3.3V Power Supply (do not connect to 5V) |
| **GND** | `GND` | - | Ground reference |
| **SCK** | `GPIO 6` | `SPI_SCK` | SPI Clock line |
| **MISO** | `GPIO 2` | `SPI_MISO` | SPI Master Input Slave Output |
| **MOSI** | `GPIO 7` | `SPI_MOSI` | SPI Master Output Slave Input |
| **NSS / CS** | `GPIO 10` | `LORA_CS` | SPI Chip Select |
| **NRESET / RST** | `GPIO 0` | `LORA_RST` | Hardware Reset control pin |
| **DIO1** | `GPIO 1` | `LORA_DIO1` | Radio Interrupt line (`TxDone` / `RxDone`) |
| **BUSY** | `GPIO 5` (or NC `-1`) | `LORA_BUSY` | Hardware Busy line (Recommended) |

> ℹ️ The firmware configures SX1262 DIO2 as the RF switch control; only DIO1 and BUSY need ESP32 GPIO connections.

---

### 1.2 I2C Sensors (AHT20, BMP280, TSL2561) Connection
Multiple I2C sensors can be connected in parallel on the same physical lines (VCC, GND, SDA, SCL) since I2C is an addressable bus protocol. The firmware automatically scans the bus and enables whichever sensors are present.

```
       +-----------------------------------------------------------+
       |                          ESP32-C3                         |
       |                                                           |
       |                 3V3   GND   IO3   IO4                     |
       +------------------+-----+-----+-----+----------------------+
                          |     |     |     |
             +------------+     |     |     +-------------+
             |  +---------+     |     +-------------+     |
             |  |               |                   |     |
       +-----+--+---------------+-------------------+-----+----+
       |    VCC GND                                SDA   SCL    |
       |                     Capteur AHT20                      |
       +--------------------------------------------------------+
             |  |               |                   |     |
       +-----+--+---------------+-------------------+-----+----+
       |    VCC GND                                SDA   SCL    |
       |       Capteur BMP280 (CSB -> 3V3, SDO -> GND/3V3)      |
       +--------------------------------------------------------+
             |  |               |                   |     |
       +-----+--+---------------+-------------------+-----+----+
       |    VCC GND                                SDA   SCL    |
       |                 Capteur TSL2561 (INT -> NC)            |
       +--------------------------------------------------------+
```

| Pin Capteur | Connexion ESP32-C3 | Description / Rôle |
|:---|:---|:---|
| **VCC** | `3V3` (3.3V) | Alimentation positive (commune à tous les capteurs) |
| **GND** | `GND` | Masse (commune à tous les capteurs) |
| **SDA** | `GPIO 3` (`I2C_SDA`) | Ligne de données I2C (partagée) |
| **SCL** | `GPIO 4` (`I2C_SCL`) | Ligne d'horloge I2C (partagée) |

#### Raccordements spécifiques pour le BMP280 :
* **CSB (Chip Select Bar)** : Laisse-le **non connecté (NC)** ou relie-le au **3.3V**. Cela force le capteur à fonctionner en mode **I2C**. *(Le relier à la masse forcerait le mode SPI, ce qu'on ne veut pas).*
* **SDO (Serial Data Out)** : Permet de choisir l'adresse I2C du capteur.
  * Relie-le à la **GND** pour forcer l'adresse `0x76`.
  * Laisse-le **non connecté** ou relié au **3.3V** pour avoir l'adresse `0x77`.
  *(Le firmware scanne les deux adresses, donc les deux branchements fonctionnent !)*

#### Raccordement spécifique pour le TSL2561 :
* **INT (Interrupt)** : Laisse-le **non connecté (NC)**. Il s'agit d'une pin d'interruption matérielle que notre firmware n'utilise pas.

---

## 📦 2. Environment Setup (Prerequisites)

Run these commands to install the necessary libraries for this node:

```bash
arduino-cli lib install "RadioLib"
arduino-cli lib install "Crypto"
arduino-cli lib install "Adafruit AHTX0"
arduino-cli lib install "Adafruit BusIO"
arduino-cli lib install "Adafruit Unified Sensor"
```

---

## 🚀 3. Compile and Upload (USB Flashing)

We provide a `Makefile` in the `lora-node/` directory to simplify all CLI operations.

### 3.1 Using the Makefile (Recommended)
Navigate to the `lora-node/` directory:
```bash
# Compile the firmware (default target)
make

# Flash the compiled binary via USB
make upload PORT=/dev/ttyACM0

# Start the serial monitor (baudrate 115200)
make monitor PORT=/dev/ttyACM0

# Clean build artifacts
make clean
```

### 3.2 Manual CLI Commands (Reference)
If executing manually, use the following commands:

```bash
# Compile only (Enable USB Serial Output on Boot)
arduino-cli compile --fqbn esp32:esp32:esp32c3:CDCOnBoot=cdc --output-dir ./build lora-node.ino

# Upload via USB
arduino-cli upload -p /dev/ttyACM0 --fqbn esp32:esp32:esp32c3:CDCOnBoot=cdc --input-dir ./build
```

---

## 4. Configure the node

Edit the values in `config.h`, then compile and upload:

```bash
make
make upload PORT=/dev/ttyACM0
make monitor PORT=/dev/ttyACM0
```

The header contains the node ID and name, LoRa frequency and modem settings, transmit interval, and 16-byte AES key. Give each node a unique ID and name, and use the same AES key on the node and gateway. Replace the all-zero example key before deployment. The node name is limited to 7 characters.
