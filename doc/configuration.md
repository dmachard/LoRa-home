# Configuration & Provisioning Guide

The **Gateway** stores configuration in non-volatile memory and supports Web Bluetooth (BLE) provisioning via `lora-gw/html/admin.html`. The **Sensor Client Node** is configured at build time (`lora-node/config.h`, overridden in gitignored `lora-node/config.local.h`) and updated over USB.

---

## 1. Gateway Configuration Portal

The Gateway hosts a responsive web dashboard accessible over HTTP and Web Bluetooth.

### Accessing the Web Interface
1. Connect to the Gateway's local IP address in your browser: `http://<gateway-ip>` (e.g. `http://192.168.1.150`).
2. Click **Administration →** in the top navigation bar.
3. Authenticate with the Admin password (default: `admin`).

### Configurable Gateway Settings
- **WiFi Settings:** SSID & Passphrase.
- **Network Mode:** DHCP or Static IP (Local IP, Gateway Router, Subnet Mask).
- **LoRa Parameters:** Frequency, bandwidth, SF, CR, and sync word (SX1262).
- **Encryption Key:** 128-bit AES-GCM network key (hexadecimal format).
- **Admin Password:** Security password for saved HTTP POST configurations.

---

## 2. Telemetry Node USB Configuration

Override defaults in `lora-node/config.local.h` (gitignored; automatically included by `lora-node/config.h`). Use a unique node ID and the same AES key and radio settings as the Gateway.

From `lora-node/`, compile and upload the new firmware:

```bash
make
make upload PORT=/dev/ttyACM0
```

The node has no BLE provisioning or configuration NVM; the compiled values take effect after upload.

---

## 3. Node Firmware Updates

Update node firmware over USB:

```bash
cd lora-node
make
make upload PORT=/dev/ttyACM0
```
