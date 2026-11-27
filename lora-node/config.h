#ifndef CONFIG_H
#define CONFIG_H

#include <stdint.h>

// Optional local overrides (gitignored). Create config.local.h to override any value below.
#if __has_include("config.local.h")
#include "config.local.h"
#endif

// ==========================================
// NODE CONFIGURATION (defaults — override in config.local.h)
// ==========================================
#ifndef NODE_ID
#define NODE_ID 1  // Unique node ID (1-15)
#endif
#ifndef NODE_NAME
#define NODE_NAME "NODE-01"  // Maximum 7 characters
#endif
#ifndef NODE_TX_INTERVAL_SECONDS
#define NODE_TX_INTERVAL_SECONDS 60
#endif
#ifndef NODE_AES_KEY_DEFINED
// Replace in config.local.h with the 16-byte key configured on the gateway.
static const uint8_t NODE_AES_KEY[16] = {
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
#endif

// ==========================================
// SX1262 RADIO CONFIGURATION
// ==========================================
#ifndef LORA_FREQUENCY_MHZ
#define LORA_FREQUENCY_MHZ 868.1f
#endif
#ifndef LORA_BANDWIDTH_KHZ
#define LORA_BANDWIDTH_KHZ 125.0f
#endif
#ifndef LORA_SPREADING_FACTOR
#define LORA_SPREADING_FACTOR 9
#endif
#ifndef LORA_CODING_RATE
#define LORA_CODING_RATE 5
#endif
#ifndef LORA_SYNC_WORD
#define LORA_SYNC_WORD 0x12
#endif
#ifndef LORA_TX_POWER_DBM
#define LORA_TX_POWER_DBM 10
#endif
#ifndef LORA_PREAMBLE_LENGTH
#define LORA_PREAMBLE_LENGTH 8
#endif

// ==========================================
// SYSTEM CONFIGURATION
// ==========================================
#ifndef WDT_TIMEOUT_S
#define WDT_TIMEOUT_S 30
#endif
#ifndef ENABLE_DEEP_SLEEP
#define ENABLE_DEEP_SLEEP true  // Set to false to disable Deep Sleep for continuous serial log debugging
#endif

// ==========================================
// I2C BUS CONFIGURATION
// ==========================================
#define I2C_SDA 3
#define I2C_SCL 4

// ==========================================
// SX1262 LoRa transceiver pin configuration
// ==========================================
#define SPI_SCK 6
#define SPI_MISO 2
#define SPI_MOSI 7
#define LORA_CS 10
#define LORA_RST 0

#define LORA_DIO1 1
#define LORA_BUSY 5

#endif // CONFIG_H
