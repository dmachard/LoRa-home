#ifndef CONFIG_H
#define CONFIG_H

#include <RadioLib.h>

// ==========================================
// SYSTEM & WATCHDOG CONFIGURATION
// ==========================================
#define WDT_TIMEOUT_S 15

// ==========================================
// BOOT BUTTON CONFIGURATION (GPIO 9)
// ==========================================
#define BOOT_BUTTON_PIN 9

// ==========================================
// I2C & OLED SCREEN CONFIGURATION
// ==========================================
#define I2C_SDA 6
#define I2C_SCL 7
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

// ==========================================
// LORA PHYSICAL TRANSCEIVER PIN CONFIG (SX1262)
// ==========================================
#define SPI_SCK 19
#define SPI_MISO 21
#define SPI_MOSI 20
#define LORA_CS 18
#define LORA_DIO1 4
#define LORA_RST 22
#define LORA_BUSY 23

// ==========================================
// LORA RF CONFIGURATION
// ==========================================
#define LORA_FREQ 868.1f
#define LORA_BW 125.0f
#define LORA_SF 9
#define LORA_CR 5
#define LORA_SYNC_WORD 0x12
#define LORA_POWER 14
#define LORA_PREAMBLE 8

// ==========================================
// SECURITY & PACKET SIZE CONFIGURATION
// ==========================================
#define TAG_SIZE 8
#define HDR_SIZE 9 // node_id(1) + seq(4) + random_id(4)

#endif // CONFIG_H
