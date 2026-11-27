// Apply build-time configuration from config.h.
void applyConfig() {
  config.node_id = NODE_ID;
  strncpy(config.node_name, NODE_NAME, sizeof(config.node_name) - 1);
  config.node_name[sizeof(config.node_name) - 1] = '\0';
  config.lora_freq = LORA_FREQUENCY_MHZ;
  config.lora_bw = LORA_BANDWIDTH_KHZ;
  config.lora_sf = LORA_SPREADING_FACTOR;
  config.lora_cr = LORA_CODING_RATE;
  config.lora_sync = LORA_SYNC_WORD;
  config.lora_power = LORA_TX_POWER_DBM;
  config.lora_preamble = LORA_PREAMBLE_LENGTH;
  memcpy(config.aes_key, NODE_AES_KEY, sizeof(config.aes_key));
  config.tx_interval = NODE_TX_INTERVAL_SECONDS;

  Serial.printf("Config.h: ID=%u, Name=%s, Freq=%.2f MHz, BW=%.1f kHz, SF=%u, Power=%d dBm, Interval=%u s\n",
                config.node_id, config.node_name, config.lora_freq, config.lora_bw,
                config.lora_sf, config.lora_power, config.tx_interval);
}
