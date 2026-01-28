/*
 * Sistema de Controle de Acesso Físico com ESP32
 * 
 * Este firmware implementa um sistema completo de controle de acesso com:
 * - Autenticação multi-fator (RFID, senha fixa, TOTP)
 * - Criptografia pós-quântica (Dilithium2) para comandos remotos
 * - Comunicação MQTT para logs e comandos
 * - Armazenamento persistente em LittleFS
 * 
 * Autor: TiConecta - Grupo TicTac
 * Data: Dezembro 2024
 */

#include <Wire.h>
#include <SPI.h>
#include <MFRC522.h>
#include <LiquidCrystal_I2C.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <Keypad.h>
#include <TOTP.h>
#include <time.h>
#include <FS.h>
#include <LittleFS.h>
#include <ArduinoJson.h>
#include <vector>
#include "mbedtls/base64.h"

extern "C" {
  #include "api.h"
  #include "sign.h"
}

// ============================================================
//           1. CONSTANTES DE CONFIGURAÇÃO
// ============================================================

// Identificação do dispositivo
const char* DEVICE_ID = "door_01";

// Configurações de rede Wi-Fi
const char* WIFI_SSID = "Galaxy blaaaa"; 
const char* WIFI_PASS = "papaigenial";   
const unsigned long WIFI_CONNECT_TIMEOUT_MS = 30000;
const unsigned long WIFI_RETRY_DELAY_MS = 500;

// Configurações MQTT
const char* MQTT_SERVER = "broker.hivemq.com";
const int   MQTT_PORT = 1883;
const unsigned long MQTT_RECONNECT_DELAY_MS = 5000;
const unsigned long HEARTBEAT_INTERVAL_MS = 60000;
const size_t MQTT_BUFFER_SIZE = 8192;

// Configurações de tempo (NTP)
const char* NTP_SERVER_1 = "pool.ntp.org";
const char* NTP_SERVER_2 = "time.nist.gov";
const unsigned long NTP_SYNC_TIMEOUT_MS = 10000;
const int NTP_MAX_RETRIES = 20;
const time_t NTP_MIN_VALID_TIME = 100000;
const int NTP_TIMESTAMP_TOLERANCE_SEC = 60;

// Configurações de hardware - Pinagem
const uint8_t PIN_LED_GREEN = 27;
const uint8_t PIN_LED_RED = 25;
const uint8_t PIN_RELAY = 26;
const bool RELAY_ACTIVE_LOW = true;
const uint8_t PIN_RFID_SS = 21;
const uint8_t PIN_RFID_RST = 22;
const uint8_t PIN_I2C_SDA = 32;
const uint8_t PIN_I2C_SCL = 33;

// Configurações do display LCD
const uint8_t LCD_I2C_ADDRESS = 0x27;
const uint8_t LCD_COLS = 16;
const uint8_t LCD_ROWS = 2;

// Configurações do teclado matricial
const byte KEYPAD_ROWS = 4;
const byte KEYPAD_COLS = 4;
const byte KEYPAD_ROW_PINS[KEYPAD_ROWS] = {4, 5, 13, 14};
const byte KEYPAD_COL_PINS[KEYPAD_COLS] = {12, 15, 16, 17};
const char KEYPAD_KEYS[KEYPAD_ROWS][KEYPAD_COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

// Configurações de sistema de arquivos
const char* FILE_USERS_DB = "/users.json";
const char* FILE_USERS_TEMP = "/users.tmp";
const char* FILE_OFFLINE_LOG = "/offline_log.txt";
const size_t JSON_DOC_SIZE = 8192;

// Configurações de timeout e delays
const unsigned long STATE_TIMEOUT_PASSWORD_MS = 10000;
const unsigned long STATE_TIMEOUT_ACCESS_GRANTED_MS = 4000;
const unsigned long STATE_TIMEOUT_ACCESS_DENIED_MS = 2000;
const unsigned long SERIAL_BAUD_RATE = 115200;

// Configurações de criptografia PQC
const size_t PQC_BUFFER_SIZE = 4096;
const size_t PQC_PUB_KEY_SIZE = 1312;
const size_t PQC_TASK_STACK_SIZE = 60000;
const int PQC_TASK_PRIORITY = 1;
const int PQC_TASK_CORE = 0;

// Chave pública Dilithium2 (substituir pela sua chave gerada)
// IMPORTANTE: Use o script keygen.py no frontend para gerar suas próprias chaves
const uint8_t PQC_PUB_KEY[PQC_PUB_KEY_SIZE] = { 
  0xD7, 0xA9, 0x49, 0xD0, 0xE6, 0x15, 0xF5, 0xE7, 0x75, 0xAE, 0x9D, 0x9F, 0xF2, 0x7C, 0x4D, 0x05, 0x04, 0x8D, 0xC4, 0x55, 0xFE, 0xD3, 0x3C, 0x07, 0x07, 0xAC, 0x96, 0x93, 0xE4, 0xCF, 0x94, 0xFB, 0x25, 0xA5, 0x1A, 0x8F, 0xFA, 0x0C, 0xBF, 0x0B, 0x01, 0x56, 0xCE, 0xF1, 0x57, 0x62, 0x2C, 0x45, 0xE7, 0xC3, 0xF5, 0xF1, 0x23, 0x71, 0xCD, 0xAA, 0x8A, 0xD1, 0xCE, 0x3E, 0xC4, 0xE3, 0xE1, 0x56, 0x83, 0xD9, 0x8E, 0xED, 0xCC, 0x7A, 0x57, 0x74, 0x13, 0x7B, 0x3C, 0xCA, 0xB7, 0xE1, 0x05, 0xED, 0x14, 0x2D, 0xDC, 0x39, 0x7E, 0x9E, 0x78, 0xA2, 0xA8, 0x3F, 0x75, 0x90, 0x62, 0xEE, 0x12, 0x08, 0x59, 0x69, 0x04, 0x04, 0x4D, 0xD6, 0x3E, 0x46, 0x25, 0x51, 0x6B, 0x2F, 0x12, 0xD9, 0x3B, 0xB9, 0x9D, 0x6D, 0x71, 0xA2, 0xE8, 0x5B, 0xD3, 0x62, 0xE2, 0xC1, 0x3D, 0xBF, 0xB0, 0x21, 0xB8, 0xC7, 0x2D, 0x04, 0xDD, 0x7D, 0x42, 0x32, 0x14, 0xC6, 0x5D, 0xB3, 0xC9, 0xAE, 0x65, 0xC4, 0x7F, 0xBB, 0x6D, 0xB4, 0x7B, 0xB6, 0xBA, 0x6A, 0xA6, 0x50, 0x6C, 0xC9, 0x64, 0x09, 0x05, 0xD7, 0x7A, 0x98, 0x1D, 0x43, 0xE1, 0xED, 0x33, 0xA5, 0x9B, 0x83, 0x06, 0xBF, 0xD2, 0x42, 0xAF, 0x16, 0xED, 0x0F, 0xA3, 0x78, 0x8D, 0x96, 0x18, 0x5A, 0xAF, 0x32, 0xBA, 0x7B, 0xF6, 0x60, 0x22, 0xE9, 0x89, 0xE3, 0x2B, 0xAC, 0x26, 0xD6, 0x97, 0x56, 0x5D, 0x7D, 0x64, 0x38, 0xBE, 0xE9, 0x33, 0xA1, 0xB8, 0xF1, 0xDE, 0x5A, 0x02, 0xA5, 0xCE, 0xC2, 0x26, 0xE3, 0xA9, 0x2D, 0x05, 0x33, 0x54, 0x10, 0xED, 0x1D, 0x12, 0x6B, 0x5D, 0x4F, 0xD0, 0x08, 0x3C, 0x6E, 0x2C, 0x3A, 0xAE, 0x51, 0xD1, 0x4B, 0x0C, 0x54, 0x67, 0x32, 0xE6, 0x5C, 0x64, 0x52, 0xD9, 0xE4, 0x6D, 0x16, 0x6A, 0x35, 0xB1, 0x1B, 0xE4, 0x34, 0xEE, 0xF3, 0x90, 0xD5, 0x19, 0xBC, 0x0E, 0x55, 0x3C, 0xDE, 0xF2, 0x0C, 0x1C, 0xD0, 0x0E, 0x71, 0xC4, 0x1C, 0x9D, 0x1B, 0x42, 0xB3, 0xC1, 0x06, 0x0C, 0x44, 0xC8, 0x37, 0x56, 0xEF, 0x1D, 0xE9, 0x15, 0xB1, 0xFE, 0x11, 0xA1, 0x8E, 0x15, 0xC7, 0x3B, 0x07, 0x1B, 0xF0, 0xB7, 0xA4, 0x90, 0x0A, 0x65, 0x3E, 0x8D, 0xF5, 0x7B, 0x1D, 0xCC, 0xAD, 0xF5, 0x46, 0x14, 0xA0, 0x89, 0x4D, 0x38, 0x93, 0x19, 0x03, 0x44, 0xCE, 0xAA, 0x80, 0x97, 0xBB, 0x72, 0x30, 0x22, 0x09, 0x97, 0x21, 0xA4, 0x34, 0xC2, 0x78, 0x91, 0xE8, 0x0E, 0xDD, 0x8F, 0xEC, 0x0C, 0xC1, 0x46, 0x6C, 0xD6, 0x44, 0xEF, 0x0E, 0x19, 0x8F, 0xB4, 0xC8, 0x80, 0xA0, 0x2B, 0x44, 0x6E, 0x13, 0x22, 0x5D, 0x19, 0x85, 0x3F, 0xE3, 0x53, 0xC3, 0x00, 0x2B, 0xFB, 0xA9, 0x20, 0xFA, 0x6E, 0xCB, 0xA1, 0xD6, 0xC0, 0xEE, 0x64, 0x36, 0x14, 0xB1, 0xCE, 0xD8, 0x72, 0x1C, 0x2D, 0x49, 0x89, 0xA8, 0xA7, 0xA5, 0xFA, 0xD9, 0x3D, 0x55, 0x7A, 0xA9, 0x00, 0xF3, 0x94, 0x78, 0x84, 0xEF, 0xE5, 0x22, 0x75, 0x91, 0xED, 0x92, 0x21, 0x52, 0x60, 0x14, 0xC8, 0x77, 0xB6, 0xE4, 0xFE, 0x06, 0x8E, 0xBB, 0x10, 0x0C, 0x90, 0x46, 0x06, 0x97, 0x68, 0x79, 0x13, 0x2D, 0x9F, 0x8E, 0x3E, 0xA3, 0x26, 0x0B, 0x7B, 0xB7, 0xEC, 0x7F, 0xC9, 0xFF, 0x02, 0x65, 0x74, 0x8D, 0x2C, 0x5B, 0x9F, 0xC7, 0x31, 0x73, 0x8F, 0xBC, 0xC6, 0xCB, 0xDF, 0x13, 0x1B, 0xF5, 0x19, 0x5F, 0x3F, 0x7A, 0x93, 0xA5, 0x74, 0xA8, 0x42, 0x1F, 0x8A, 0x39, 0x22, 0x0A, 0x7F, 0xFA, 0x78, 0x18, 0xED, 0xE5, 0x70, 0xFD, 0x74, 0x2D, 0xEA, 0xFE, 0xFE, 0x99, 0x70, 0x5D, 0x0D, 0x89, 0x6C, 0xD3, 0x26, 0x79, 0x5D, 0xE6, 0x23, 0x8E, 0x13, 0x7B, 0xED, 0xBD, 0x6A, 0x8E, 0x6E, 0x46, 0x95, 0x0A, 0xC4, 0x80, 0xD3, 0x77, 0x83, 0xEB, 0xFA, 0x23, 0x95, 0x1C, 0xF3, 0x7A, 0xFB, 0x64, 0xC1, 0xFC, 0xFB, 0x69, 0xFD, 0xD4, 0xD5, 0xD6, 0x53, 0x92, 0xE6, 0xB0, 0xD3, 0xEE, 0xBC, 0xE6, 0xEC, 0x45, 0xAF, 0xD4, 0x6C, 0x25, 0xE1, 0x0A, 0xA1, 0x95, 0xE4, 0x8D, 0xBB, 0x9C, 0x59, 0xAE, 0x6A, 0xD1, 0x07, 0x90, 0x49, 0xD7, 0x63, 0xBA, 0x66, 0x15, 0xB7, 0xF9, 0x45, 0x05, 0x7C, 0x20, 0xB4, 0x7D, 0x27, 0x27, 0x86, 0x41, 0x5C, 0x50, 0xE5, 0x9C, 0x30, 0x83, 0x69, 0x64, 0xD3, 0xF3, 0xAC, 0x4D, 0x49, 0x68, 0x98, 0x3B, 0xF2, 0xE3, 0x49, 0x88, 0x04, 0x06, 0x16, 0xEF, 0xCE, 0xAB, 0x71, 0x86, 0xAF, 0x44, 0xBF, 0xEF, 0x79, 0xBD, 0xE2, 0x0B, 0x02, 0x67, 0x9F, 0xEB, 0x61, 0x05, 0x93, 0xB2, 0xE9, 0xA4, 0x6E, 0x40, 0xC0, 0xF2, 0x1A, 0xE2, 0x51, 0x2D, 0x9E, 0x62, 0x0E, 0xD2, 0x93, 0x3F, 0x13, 0x0F, 0x1E, 0x48, 0x0D, 0x02, 0x15, 0xD6, 0x96, 0x32, 0x8A, 0x42, 0x8E, 0x63, 0x92, 0xE2, 0x48, 0x81, 0x20, 0x62, 0xA6, 0x89, 0x71, 0x6C, 0x3D, 0x5B, 0xAA, 0x06, 0xE3, 0x45, 0xC4, 0x32, 0x34, 0xED, 0x4D, 0x73, 0x87, 0x68, 0x8C, 0x05, 0x4B, 0xB2, 0xF2, 0x61, 0xD9, 0xF1, 0x77, 0xDF, 0x95, 0x65, 0x6B, 0xDD, 0x39, 0x0E, 0x4D, 0x29, 0x33, 0x3E, 0x23, 0x27, 0x73, 0x36, 0xE7, 0x5D, 0x0E, 0x82, 0x9C, 0xE9, 0xA3, 0xB3, 0xA1, 0xFF, 0xB4, 0xA6, 0x80, 0xB4, 0x19, 0x81, 0xB5, 0x75, 0xB8, 0x35, 0xC5, 0x98, 0x2B, 0x3D, 0xB6, 0xCE, 0x51, 0x3C, 0x8B, 0xF4, 0x3D, 0xCA, 0xDA, 0x6B, 0x44, 0x52, 0x1F, 0xE2, 0xE6, 0xBD, 0x8B, 0x8B, 0x3C, 0xC5, 0x45, 0xA3, 0xBB, 0x1F, 0x90, 0xD4, 0xA5, 0x39, 0x49, 0x75, 0xFE, 0xB0, 0xB7, 0x5C, 0x18, 0xAC, 0x50, 0x70, 0xDD, 0x3B, 0x6A, 0xFE, 0xAF, 0x8F, 0x92, 0x22, 0x21, 0xA6, 0xFB, 0xD2, 0x69, 0xCB, 0x11, 0xE5, 0x0C, 0xCA, 0x0D, 0xC1, 0xAC, 0x83, 0xDA, 0x3E, 0x88, 0xAE, 0xBF, 0xCF, 0xE7, 0x26, 0xC6, 0x81, 0x91, 0xAC, 0x34, 0x91, 0x36, 0x2C, 0x44, 0x74, 0x2B, 0x5D, 0x8F, 0x0A, 0xD0, 0x40, 0x22, 0xC1, 0xCB, 0xB1, 0xBA, 0x1B, 0x5F, 0x72, 0xA0, 0x84, 0x67, 0x9B, 0x0C, 0x87, 0xFB, 0xCB, 0x15, 0x91, 0x56, 0x64, 0x9E, 0x2D, 0xDE, 0x41, 0xB3, 0x7C, 0x9E, 0xCE, 0xC1, 0xF7, 0x8F, 0xF8, 0x66, 0x66, 0x92, 0x14, 0xFF, 0x55, 0x98, 0x45, 0x2A, 0xC4, 0x24, 0xE4, 0x0A, 0xD3, 0x18, 0xDA, 0x7A, 0xB1, 0x2E, 0x56, 0x18, 0x05, 0x95, 0x0A, 0x8A, 0xF5, 0x63, 0x48, 0x13, 0x88, 0x67, 0xF7, 0xA0, 0x5A, 0x3C, 0xB5, 0xC1, 0x4B, 0x3C, 0x98, 0xC8, 0x28, 0x8B, 0x04, 0xB2, 0x70, 0x3F, 0x87, 0x14, 0xF9, 0xEB, 0xED, 0xFE, 0x28, 0xBF, 0x56, 0xD7, 0xD4, 0x01, 0x71, 0xD5, 0x12, 0x19, 0x58, 0x41, 0x5A, 0xB8, 0xE3, 0x91, 0xFD, 0xF5, 0xD5, 0xDD, 0x88, 0xC3, 0x39, 0x8E, 0xF2, 0x6F, 0x67, 0x5C, 0xE0, 0x3E, 0xC5, 0xAF, 0xF0, 0xA6, 0x0D, 0xF5, 0x34, 0x90, 0xFA, 0x8F, 0x5D, 0x39, 0xDF, 0xB5, 0x5A, 0x59, 0x11, 0x3A, 0x26, 0xAE, 0x9A, 0x6A, 0x4F, 0x6D, 0x41, 0x9F, 0x91, 0x83, 0xDA, 0xE6, 0xF7, 0xB7, 0x1E, 0xB1, 0x8F, 0xD1, 0x4A, 0xD9, 0x77, 0x35, 0xE7, 0xD8, 0xD9, 0xCF, 0xCE, 0xE6, 0x4A, 0x1F, 0x41, 0xB3, 0x6E, 0xC0, 0x69, 0xEC, 0x93, 0xA6, 0xA2, 0x6A, 0xAE, 0x59, 0x48, 0xAF, 0x68, 0x4F, 0x8C, 0x43, 0x17, 0x90, 0x93, 0xE7, 0x22, 0x6C, 0x16, 0x01, 0x7B, 0x86, 0xD6, 0x34, 0xED, 0x92, 0x7D, 0xF9, 0xF8, 0x1C, 0x39, 0xED, 0xFE, 0xA0, 0xC7, 0xEC, 0xD3, 0xB1, 0xA0, 0x56, 0xAB, 0x54, 0x3E, 0x3F, 0x5D, 0x78, 0xA4, 0xA9, 0x52, 0x98, 0x47, 0xF9, 0x11, 0x7F, 0xA1, 0xDB, 0xC1, 0xC8, 0x45, 0x5C, 0xAB, 0xEC, 0x96, 0x2E, 0xD9, 0x4A, 0x75, 0x55, 0xF5, 0x66, 0xCE, 0x12, 0x4B, 0x48, 0x48, 0x26, 0xF0, 0x57, 0xC4, 0x47, 0xE1, 0x5D, 0xFE, 0xD9, 0x25, 0xD0, 0x22, 0x5B, 0x54, 0xEF, 0x11, 0xCB, 0x62, 0x37, 0x8E, 0x30, 0x20, 0x42, 0x4C, 0x44, 0x3E, 0xEE, 0xA9, 0xC4, 0x07, 0x9C, 0x10, 0xF3, 0x33, 0x66, 0xB3, 0xA2, 0x55, 0x5E, 0x48, 0xDC, 0xB3, 0x55, 0x3C, 0x2A, 0x6B, 0x6E, 0xBB, 0x9D, 0xA9, 0x1D, 0x84, 0xFF, 0xF8, 0x26, 0xF0, 0x08, 0xAF, 0x65, 0xE1, 0x7A, 0xDE, 0x96, 0xDB, 0x4C, 0x73, 0x11, 0xED, 0xC9, 0xEF, 0x92, 0xE7, 0xA9, 0xF2, 0x2A, 0x57, 0x06, 0xAF, 0xC8, 0xC1, 0xC4, 0x04, 0x4B, 0x62, 0xB4, 0xE4, 0x30, 0x6F, 0xDD, 0xEE, 0xA6, 0xAD, 0xE2, 0x1F, 0xC8, 0x33, 0x0D, 0x88, 0x5A, 0xA9, 0x26, 0x59, 0xBF, 0xB1, 0x4D, 0xC6, 0x70, 0x35, 0x9E, 0x95, 0x6C, 0x9C, 0xCC, 0x66, 0x7A, 0xAD, 0x6E, 0xCA, 0x44, 0xAE, 0x27, 0x69, 0xBE, 0x89, 0x87, 0x67, 0xD2, 0x2D, 0xCA, 0xA8, 0x3E, 0x51, 0x9B, 0x7B, 0xEE, 0x9B, 0xE7, 0xF4, 0xE6, 0xCD, 0x2F, 0x70, 0xC4, 0xF5, 0xD9, 0xAF, 0x26, 0xAE, 0x83, 0x1B, 0x4A, 0x66, 0xF8, 0xBF, 0x46, 0xDA, 0xE9, 0xA4, 0xA9, 0xF8, 0xB5, 0x80, 0xE3, 0xBD, 0x63, 0x44, 0x5A, 0xB6, 0x51, 0xEA, 0x18, 0x91, 0x48, 0xD9, 0xED, 0xD5, 0xDD, 0xA4, 0xC3, 0x59, 0xCB, 0x0A, 0x5E, 0xDE, 0xF1, 0x45, 0x63, 0x0B, 0x3F, 0x0A, 0xFF, 0x3E, 0xBA, 0xE5, 0x83, 0x59, 0x1F, 0xF9, 0xF5, 0x4E, 0x8D, 0x8E, 0x68, 0x1D, 0x5E, 0xB6, 0x55, 0xF7, 0xEB, 0xA3, 0x18, 0xA8, 0x17, 0x74, 0x41, 0xA4, 0xE3, 0x8C, 0xD0, 0x74, 0xC3, 0x8B, 0x14, 0xB8, 0x01, 0x22, 0x8F, 0x2B, 0xB6, 0x84, 0x45, 0xB6, 0xD3, 0xCE, 0x0F, 0xCF, 0xA9, 0x26, 0xD1, 0x38, 0xE9, 0x87, 0x4E, 0xD4, 0xC7, 0xA5, 0x2C, 0x86, 0x5E, 0x83, 0x08, 0xEE, 0xA0, 0xE5 
};

// ============================================================
//           2. ESTRUTURAS DE DADOS E ENUMS
// ============================================================

/**
 * Estados possíveis do sistema de controle de acesso
 */
enum SystemState { 
  STATE_IDLE,              // Estado inicial, aguardando entrada
  STATE_WAIT_PASS,         // Aguardando senha após leitura de RFID
  STATE_ACCESS_GRANTED,    // Acesso concedido
  STATE_ACCESS_DENIED      // Acesso negado
};

/**
 * Estrutura de dados para representar um usuário
 */
struct User { 
  String nome;           // Nome do usuário
  String uid;            // UID da tag RFID (hexadecimal)
  String fixedPass;       // Senha fixa (opcional)
  String totpSecret;      // Secret TOTP em hexadecimal (opcional)
  bool isAdmin;           // Indica se é administrador
};

/**
 * Estrutura para encapsular estado do sistema
 */
struct SystemStateData {
  SystemState currentState;
  int pendingUserIndex;
  String currentScannedUID;
  String inputBuffer;
  unsigned long stateTimer;
  
  SystemStateData() : currentState(STATE_IDLE), pendingUserIndex(-1), 
                      currentScannedUID(""), inputBuffer(""), stateTimer(0) {}
};

/**
 * Estrutura para encapsular estado de processamento PQC
 */
struct PQCState {
  volatile bool jobFinished;
  volatile bool result;
  bool hasPendingCommand;
  bool isProcessing;
  String pendingCmdStr;
  long pendingTimestamp;
  String pendingSignature;
  String pendingJsonPayload;
  
  PQCState() : jobFinished(false), result(false), hasPendingCommand(false),
               isProcessing(false), pendingCmdStr(""), pendingTimestamp(0),
               pendingSignature(""), pendingJsonPayload("") {}
};

// ============================================================
//           3. VARIÁVEIS GLOBAIS (ENCAPSULADAS)
// ============================================================

// Instâncias de hardware
LiquidCrystal_I2C lcd(LCD_I2C_ADDRESS, LCD_COLS, LCD_ROWS);
MFRC522 rfid(PIN_RFID_SS, PIN_RFID_RST);
WiFiClient espClient;
PubSubClient mqttClient(espClient);
Keypad keypad = Keypad(makeKeymap((char*)KEYPAD_KEYS), 
                                (byte*)KEYPAD_ROW_PINS, 
                                (byte*)KEYPAD_COL_PINS, 
                                KEYPAD_ROWS, KEYPAD_COLS);

// Dados do sistema
std::vector<User> users;
SystemStateData systemState;
PQCState pqcState;

// Tópicos MQTT
String topicCmdStr;
String topicLogStr;

// Timers
unsigned long lastHeartbeatTime = 0;

// Buffers para criptografia PQC
uint8_t pqc_input_sm[PQC_BUFFER_SIZE]; 
uint8_t pqc_output_m[PQC_BUFFER_SIZE];

// ============================================================
//           4. FUNÇÕES DE CRIPTOGRAFIA E TEMPO
// ============================================================

/**
 * Obtém o timestamp atual do sistema
 * @return Timestamp Unix atual
 */
time_t getNow() { 
    time_t now; 
    time(&now); 
    return now; 
}

/**
 * Converte string hexadecimal para array de bytes
 * @param hex String hexadecimal (ex: "A1B2C3")
 * @param bytes Array de bytes de saída
 * @param length Tamanho esperado do array
 */
void hexStringToBytes(String hex, uint8_t* bytes, int length) { 
  if (hex.length() < length * 2) {
    Serial.println("[ERRO] String hex muito curta");
    return;
  }
  
  for(int i = 0; i < length; i++) { 
    char c1 = hex[2*i];
    char c2 = hex[2*i+1]; 
    bytes[i] = (strtol(String(c1).c_str(), NULL, 16) << 4) | 
                strtol(String(c2).c_str(), NULL, 16);
  } 
}

/**
 * Verifica assinatura digital PQC (Dilithium2)
 * @param message Mensagem original
 * @param sigBase64 Assinatura em Base64
 * @return true se assinatura válida, false caso contrário
 */
bool verifyPQC(String message, String sigBase64) {
  Serial.println("\n>> [PQC] Validando assinatura...");
    unsigned long start = millis();
    size_t sig_len = 0;
    
  // Decodifica Base64
  int ret = mbedtls_base64_decode(pqc_input_sm, sizeof(pqc_input_sm), &sig_len, 
                                   (const unsigned char*)sigBase64.c_str(), 
                                   sigBase64.length());
  if (ret != 0) {
    Serial.printf(">> [PQC] Erro ao decodificar Base64: %d\n", ret);
    return false;
  }
  
  // Verifica tamanho do buffer
  if (sig_len + message.length() > sizeof(pqc_input_sm)) {
    Serial.println(">> [PQC] Mensagem muito grande para buffer");
    return false;
  }
  
  // Concatena mensagem após assinatura
    memcpy(pqc_input_sm + sig_len, message.c_str(), message.length());
    
    unsigned long long smlen = sig_len + message.length();
    size_t mlen_out; 
  int res = crypto_sign_open(pqc_output_m, &mlen_out, pqc_input_sm, smlen, 
                              NULL, 0, PQC_PUB_KEY);
    
  unsigned long elapsed = millis() - start;
  Serial.printf(">> [PQC] Tempo CPU: %lu ms | Resultado: %d\n", elapsed, res);
    return (res == 0);
}

// ============================================================
//           5. FUNÇÕES DE LOGS E SINCRONIZAÇÃO
// ============================================================

/**
 * Salva log offline quando MQTT está desconectado
 * @param jsonLog Log em formato JSON
 */
void saveLogOffline(String jsonLog) {
  File file = LittleFS.open(FILE_OFFLINE_LOG, "a");
  if (file) { 
    file.println(jsonLog); 
    file.close(); 
  } else {
    Serial.println("[ERRO] Falha ao salvar log offline");
  }
}

/**
 * Publica mensagem via MQTT ou salva offline
 * @param json Mensagem em formato JSON
 */
void publishMessage(String json) {
    if (mqttClient.connected()) {
    bool published = mqttClient.publish(topicLogStr.c_str(), json.c_str());
    if (!published) {
      Serial.println("[ERRO] Falha ao publicar mensagem MQTT");
      // Salva offline como fallback
      if (json.indexOf("\"m\":\"HEARTBEAT\"") == -1) {
        saveLogOffline(json);
      }
    }
    } else {
    // Salva offline se não for heartbeat
        if (json.indexOf("\"m\":\"HEARTBEAT\"") == -1) {
            saveLogOffline(json);
        }
    }
}

/**
 * Envia heartbeat para indicar que o dispositivo está online
 */
void sendHeartbeat() {
    unsigned long nowMs = millis();
    String hb = "{\"dev\":\"" + String(DEVICE_ID) + "\"," +
                "\"ts\":" + String(getNow()) + "," +
                "\"m\":\"HEARTBEAT\"," +
                "\"up_ms\":" + String(nowMs) + "," +     
                "\"rssi\":" + String(WiFi.RSSI()) + "," + 
                "\"heap\":" + String(ESP.getFreeHeap()) + "}"; 
    
    publishMessage(hb);
  Serial.println("[INFO] Heartbeat enviado");
}

/**
 * Registra evento de acesso no MQTT
 * @param user Nome ou UID do usuário
 * @param method Método de autenticação (RFID_PASS, TOTP, MQTT_PQC)
 * @param status Status da operação (OK, DENIED)
 * @param reason Razão ou detalhes adicionais
 */
void logToMqtt(String user, String method, String status, String reason) {
  String json = "{\"dev\":\"" + String(DEVICE_ID) + 
                "\",\"ts\":" + String(getNow()) + 
                ",\"src\":\"live\",\"u\":\"" + user + 
                "\",\"m\":\"" + method + 
                "\",\"s\":\"" + status + 
                "\",\"r\":\"" + reason + "\"}";
    publishMessage(json);
}

/**
 * Sincroniza logs offline quando MQTT reconecta
 */
void syncOfflineLogs() {
  if (!LittleFS.exists(FILE_OFFLINE_LOG)) {
    return;
  }
  
  File file = LittleFS.open(FILE_OFFLINE_LOG, "r");
  if (!file) {
    Serial.println("[ERRO] Falha ao abrir arquivo de logs offline");
    return;
  }
  
  int synced = 0;
    while (file.available()) {
    String line = file.readStringUntil('\n'); 
    line.trim();
    
        if (line.length() > 0 && mqttClient.connected()) {
             line.replace("\"src\":\"live\"", "\"src\":\"buffer\"");
      bool published = mqttClient.publish(topicLogStr.c_str(), line.c_str());
      if (published) {
        synced++;
        delay(50); // Pequeno delay para evitar sobrecarga
      }
        }
    }
  
    file.close(); 
  LittleFS.remove(FILE_OFFLINE_LOG);
  Serial.printf("[INFO] %d logs offline sincronizados\n", synced);
}

// ============================================================
//           6. FUNÇÕES DE ARMAZENAMENTO E USUÁRIOS
// ============================================================

/**
 * Salva lista de usuários no sistema de arquivos
 * @return true se salvou com sucesso, false caso contrário
 */
bool saveUsers() {
  DynamicJsonDocument doc(JSON_DOC_SIZE);
    JsonArray array = doc.to<JsonArray>();
    
  // Serializa usuários para JSON
    for (const auto& u : users) { 
        JsonObject obj = array.createNestedObject(); 
    obj["n"] = u.nome; 
    obj["u"] = u.uid; 
    obj["p"] = u.fixedPass; 
    obj["t"] = u.totpSecret; 
    obj["a"] = u.isAdmin;
    }

  // Salva em arquivo temporário primeiro (atomicidade)
  File file = LittleFS.open(FILE_USERS_TEMP, "w"); 
  if (!file) { 
    Serial.println("[ERRO] Falha ao abrir arquivo temporário");
    return false;
  } 
    
    if (serializeJson(doc, file) == 0) {
    Serial.println("[ERRO] Falha ao escrever JSON");
        file.close();
    return false;
    }
    file.close();

  // Substitui arquivo antigo pelo novo (operação atômica)
  if (LittleFS.exists(FILE_USERS_DB)) {
    LittleFS.remove(FILE_USERS_DB);
  }
  
  if (!LittleFS.rename(FILE_USERS_TEMP, FILE_USERS_DB)) {
    Serial.println("[ERRO] Falha ao renomear arquivo");
    return false;
  }
  
  Serial.printf("[INFO] %d usuários salvos com sucesso\n", users.size());
  return true;
}

/**
 * Carrega lista de usuários do sistema de arquivos
 * @return true se carregou com sucesso, false caso contrário
 */
bool loadUsers() {
    users.clear();
    
  if (!LittleFS.exists(FILE_USERS_DB)) { 
    Serial.println("[INFO] Banco de dados não encontrado. Criando vazio.");
    return saveUsers(); 
    }

  File file = LittleFS.open(FILE_USERS_DB, "r"); 
  if (!file) {
    Serial.println("[ERRO] Falha ao abrir arquivo de usuários");
    return false;
  }

  DynamicJsonDocument doc(JSON_DOC_SIZE); 
    DeserializationError error = deserializeJson(doc, file);
    
    if (error) {
    Serial.printf("[ERRO] Erro ao deserializar JSON: %s\n", error.c_str());
        file.close();
    return false;
    }

  // Carrega usuários do JSON
    JsonArray array = doc.as<JsonArray>();
    for(JsonObject obj : array) { 
        users.push_back({
            obj["n"].as<String>(), 
            obj["u"].as<String>(), 
            obj["p"].as<String>(), 
            obj["t"].as<String>(), 
            obj["a"].as<bool>()
        }); 
    }
  
    file.close();
  Serial.printf("[INFO] %d usuários carregados\n", users.size());
  return true;
}

/**
 * Busca índice de usuário pelo UID
 * @param uid UID da tag RFID
 * @return Índice do usuário ou -1 se não encontrado
 */
int findUserIndex(String uid) { 
  for(int i = 0; i < users.size(); i++) {
    if (users[i].uid.equalsIgnoreCase(uid)) {
      return i; 
    }
  }
    return -1;
}

// ============================================================
//           7. FUNÇÕES DE CONTROLE DE ACESSO
// ============================================================

/**
 * Concede acesso ao usuário
 * @param userName Nome do usuário
 * @param method Método de autenticação utilizado
 */
void grantAccess(String userName, String method) {
  lcd.clear(); 
  lcd.print("Bem-vindo"); 
  lcd.setCursor(0, 1); 
  lcd.print(userName);
  
  digitalWrite(PIN_LED_GREEN, HIGH); 
  digitalWrite(PIN_RELAY, RELAY_ACTIVE_LOW ? LOW : HIGH);
  
  logToMqtt(userName, method, "OK", "OPEN");
  
  systemState.currentState = STATE_ACCESS_GRANTED; 
  systemState.stateTimer = millis();
}

/**
 * Nega acesso ao usuário
 * @param reason Razão da negação
 * @param userUID UID do usuário (ou "UNKNOWN")
 */
void denyAccess(String reason, String userUID) {
  lcd.clear(); 
  lcd.print("NEGADO");
  
  digitalWrite(PIN_LED_RED, HIGH);
  
  logToMqtt(userUID, "ERR", "DENIED", reason);
  
  systemState.currentState = STATE_ACCESS_DENIED; 
  systemState.stateTimer = millis();
}

/**
 * Reseta sistema para estado IDLE
 */
void resetToIdle() {
  systemState.currentState = STATE_IDLE;
  systemState.inputBuffer = ""; 
  systemState.pendingUserIndex = -1; 
  systemState.currentScannedUID = "";
  
  digitalWrite(PIN_LED_GREEN, LOW); 
  digitalWrite(PIN_LED_RED, LOW); 
  digitalWrite(PIN_RELAY, RELAY_ACTIVE_LOW ? HIGH : LOW);
  
  lcd.clear(); 
  lcd.print("Aproxime TAG ou"); 
  lcd.setCursor(0, 1); 
  lcd.print("digite o CODIGO");
}

/**
 * Verifica código TOTP
 * @param code Código TOTP digitado
 * @return true se código válido, false caso contrário
 */
bool checkTOTP(String code) {
    long now = getNow();
  
  // Verifica código para todos os usuários
    for (const auto& u : users) {
    if (u.totpSecret.length() < 10) {
      continue; // Secret muito curto, ignora
    }
    
    int keyLen = u.totpSecret.length() / 2; 
    uint8_t keyBytes[keyLen];
    
        hexStringToBytes(u.totpSecret, keyBytes, keyLen);
        TOTP t(keyBytes, keyLen);
    
    if (code == String(t.getCode(now))) { 
      grantAccess(u.nome, "TOTP"); 
      return true; 
    }
  }
  
    return false;
}

// ============================================================
//           8. FUNÇÕES DE COMANDOS E TASKS
// ============================================================

/**
 * Executa comando recebido via MQTT
 * @param cmd Comando a executar
 * @param doc Documento JSON com dados do comando
 */
void executeCommand(String cmd, DynamicJsonDocument& doc) {
    if (cmd == "ping_manual") {
        logToMqtt("SISTEMA", "PING", "PONG", "MANUAL_CHECK");
    return;
    }

  if (cmd == "open") {
    grantAccess("REMOTO", "MQTT_PQC");
    return;
  }
    
    if (cmd == "clear_db") {
        users.clear(); 
    if (saveUsers()) {
        logToMqtt("SYSTEM", "DB_RESET", "OK", "SYNC_STARTED");
      Serial.println("[INFO] Banco de dados limpo via comando remoto");
    } else {
      logToMqtt("SYSTEM", "DB_RESET", "ERROR", "SAVE_FAILED");
      Serial.println("[ERRO] Falha ao salvar banco após limpeza");
    }
    return;
    }

    if (cmd == "add") {
       User u; 
       u.nome = doc["n"].as<String>(); 
       u.uid = doc["u"].as<String>();
       u.fixedPass = doc["p"].as<String>(); 
       u.totpSecret = doc["t"].as<String>(); 
       u.isAdmin = doc["a"].as<bool>();
       
    if (findUserIndex(u.uid) == -1) { 
           users.push_back(u); 
      if (saveUsers()) {
           logToMqtt("SYSTEM", "ADD", "OK", u.nome);
      } else {
        logToMqtt("SYSTEM", "ADD", "ERROR", "SAVE_FAILED");
        users.pop_back(); // Reverte se falhou ao salvar
       }
    } else {
      logToMqtt("SYSTEM", "ADD", "ERROR", "DUPLICATE_UID");
    }
    return;
    }
    
    if (cmd == "del") {
       String uid = doc["u"].as<String>();
       int idx = findUserIndex(uid);
    if (idx != -1) { 
      users.erase(users.begin() + idx); 
      if (saveUsers()) {
           logToMqtt("SYSTEM", "DEL", "OK", uid);
      } else {
        logToMqtt("SYSTEM", "DEL", "ERROR", "SAVE_FAILED");
        // Nota: Não há como reverter erase facilmente
      }
    } else {
      logToMqtt("SYSTEM", "DEL", "ERROR", "USER_NOT_FOUND");
    }
    return;
  }
  
  // Comando desconhecido
  logToMqtt("SYSTEM", "UNKNOWN_CMD", "ERROR", cmd);
  Serial.printf("[ERRO] Comando desconhecido: %s\n", cmd.c_str());
}

/**
 * Task FreeRTOS para processar verificação PQC em core separado
 * @param parameter Parâmetro não utilizado
 */
void taskProcessPQC(void * parameter) {
    long now = getNow();
    
  // Verifica timestamp (prevenção de replay attacks)
  if (now > NTP_MIN_VALID_TIME && 
      abs(now - pqcState.pendingTimestamp) > NTP_TIMESTAMP_TOLERANCE_SEC) {
    Serial.println("[ERRO] Timestamp fora da tolerância");
    pqcState.result = false;
  } else {
    String msgToCheck = pqcState.pendingCmdStr + "|" + String(pqcState.pendingTimestamp);
    
    if (verifyPQC(msgToCheck, pqcState.pendingSignature)) {
      pqcState.result = true; 
    } else {
      pqcState.result = false; 
        }
    }
    
  pqcState.jobFinished = true;
    vTaskDelete(NULL); 
}

/**
 * Callback MQTT para receber comandos
 * @param topic Tópico MQTT
 * @param payload Payload da mensagem
 * @param length Tamanho do payload
 */
void mqttCallback(char* topic, byte* payload, unsigned int length) {
  if (pqcState.hasPendingCommand || pqcState.isProcessing) {
    Serial.println("[INFO] Comando pendente, ignorando novo");
    return;
  }

  String msg;
  for (int i = 0; i < length; i++) {
    msg += (char)payload[i];
  }
  
  DynamicJsonDocument doc(JSON_DOC_SIZE); 
  DeserializationError error = deserializeJson(doc, msg);
  
  if (error) {
    Serial.printf("[ERRO] Erro ao deserializar JSON: %s\n", error.c_str());
    return;
  }
  
  if (!doc.containsKey("cmd") || !doc.containsKey("sig")) {
    Serial.println("[ERRO] Comando sem campos obrigatórios");
    return;
  }

  pqcState.pendingCmdStr = doc["cmd"].as<String>();
  pqcState.pendingTimestamp = doc["ts"].as<long>();
  pqcState.pendingSignature = doc["sig"].as<String>();
  pqcState.pendingJsonPayload = msg;
  
  pqcState.hasPendingCommand = true;
  Serial.println("[INFO] Comando PQC recebido e pendente");
}

/**
 * Reconecta ao broker MQTT
 * @return true se conectou com sucesso, false caso contrário
 */
bool reconnectMqtt() {
  String cid = "ESP_PQC_" + String(DEVICE_ID) + "_" + String(random(9999));
  
  if (mqttClient.connect(cid.c_str())) {
    bool subscribed = mqttClient.subscribe(topicCmdStr.c_str());
    if (subscribed) {
      Serial.println("[INFO] MQTT conectado e inscrito");
    syncOfflineLogs();
    sendHeartbeat();
      return true;
    } else {
      Serial.println("[ERRO] Falha ao inscrever no tópico");
      return false;
    }
  } else {
    Serial.println("[ERRO] Falha ao conectar MQTT");
    return false;
  }
}

// ============================================================
//           9. FUNÇÕES DE INICIALIZAÇÃO
// ============================================================

/**
 * Inicializa sistema de arquivos LittleFS
 * @return true se inicializou com sucesso, false caso contrário
 */
bool initFilesystem() {
  if (!LittleFS.begin(true)) {
    Serial.println("[ERRO] Falha ao inicializar LittleFS. Formatando...");
    if (!LittleFS.begin()) {
      Serial.println("[ERRO] Falha crítica no sistema de arquivos");
      return false;
  }
  }
  Serial.println("[INFO] Sistema de arquivos inicializado");
  return true;
}

/**
 * Inicializa conexão Wi-Fi
 * @return true se conectou com sucesso, false caso contrário
 */
bool initWiFi() {
  Serial.print("[INFO] Conectando ao Wi-Fi");
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  
  unsigned long startTime = millis();
  while (WiFi.status() != WL_CONNECTED) {
    if (millis() - startTime > WIFI_CONNECT_TIMEOUT_MS) {
      Serial.println("\n[ERRO] Timeout ao conectar Wi-Fi");
      return false;
    }
    delay(WIFI_RETRY_DELAY_MS);
    Serial.print(".");
  }
  
  Serial.println("\n[INFO] Wi-Fi conectado");
  Serial.printf("[INFO] IP: %s\n", WiFi.localIP().toString().c_str());
  return true;
}

/**
 * Sincroniza tempo via NTP
 * @return true se sincronizou com sucesso, false caso contrário
 */
bool syncNTP() {
  Serial.print("[INFO] Sincronizando NTP");
  configTime(0, 0, NTP_SERVER_1, NTP_SERVER_2);
  
  time_t now = time(nullptr);
  int retry = 0;
  
  while (now < NTP_MIN_VALID_TIME && retry < NTP_MAX_RETRIES) { 
    delay(500); 
    now = time(nullptr); 
    Serial.print("."); 
    retry++;
  }
  
  if (now >= NTP_MIN_VALID_TIME) {
    Serial.println("\n[INFO] Tempo sincronizado");
    return true;
  } else {
    Serial.println("\n[ERRO] Falha ao sincronizar tempo");
    return false;
  }
}

/**
 * Inicializa hardware (sensores e atuadores)
 */
void initHardware() {
  // Inicializa I2C para LCD
  Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL);
  lcd.init(); 
  lcd.backlight();
  
  // Configura pinos de saída
  pinMode(PIN_LED_GREEN, OUTPUT); 
  pinMode(PIN_LED_RED, OUTPUT); 
  pinMode(PIN_RELAY, OUTPUT);
  digitalWrite(PIN_RELAY, RELAY_ACTIVE_LOW ? HIGH : LOW);
  
  // Inicializa RFID
  SPI.begin(); 
  rfid.PCD_Init();
  
  Serial.println("[INFO] Hardware inicializado");
}

// ============================================================
//           10. SETUP E LOOP PRINCIPAIS
// ============================================================

/**
 * Função de inicialização do sistema
 */
void setup() {
  Serial.begin(SERIAL_BAUD_RATE);
  delay(1000);
  
  Serial.println("\n========================================");
  Serial.println("  Sistema de Controle de Acesso");
  Serial.println("  TiConecta - Grupo TicTac");
  Serial.println("========================================\n");
  
  // Inicializa hardware
  initHardware();
  
  // Inicializa sistema de arquivos
  if (!initFilesystem()) {
    Serial.println("[ERRO] Sistema de arquivos não disponível");
  }
  
  // Carrega usuários
  if (!loadUsers()) {
    Serial.println("[ERRO] Falha ao carregar usuários");
  }
  
  // Configura MQTT
  mqttClient.setBufferSize(MQTT_BUFFER_SIZE);
  topicCmdStr = "sistema/" + String(DEVICE_ID) + "/comando";
  topicLogStr = "sistema/" + String(DEVICE_ID) + "/log";
  mqttClient.setServer(MQTT_SERVER, MQTT_PORT);
  mqttClient.setCallback(mqttCallback);
  
  // Conecta Wi-Fi
  if (!initWiFi()) {
    Serial.println("[ERRO] Wi-Fi não disponível. Sistema funcionará offline.");
  }
  
  // Sincroniza tempo
  if (!syncNTP()) {
    Serial.println("[AVISO] Tempo não sincronizado. TOTP pode não funcionar.");
  }
  
  // Estado inicial
  resetToIdle();
  
  Serial.println("\n[INFO] Sistema inicializado e pronto\n");
}

/**
 * Loop principal do sistema
 */
void loop() {
  unsigned long nowMs = millis();

  // Gerencia conexão Wi-Fi e MQTT
  if (WiFi.status() == WL_CONNECTED) {
    if (!mqttClient.connected()) {
      reconnectMqtt();
    }
    mqttClient.loop();
  } else {
    // Tenta reconectar Wi-Fi
    if (nowMs % 10000 == 0) { // A cada 10 segundos
      initWiFi();
    }
  }

  // Envia heartbeat periódico
  if (nowMs - lastHeartbeatTime > HEARTBEAT_INTERVAL_MS) {
      lastHeartbeatTime = nowMs;
      sendHeartbeat();
  }

  // Processa comandos PQC pendentes
  if (pqcState.hasPendingCommand && !pqcState.isProcessing) {
    pqcState.isProcessing = true;
    pqcState.jobFinished = false; 
    pqcState.result = false;
      
    xTaskCreatePinnedToCore(taskProcessPQC, "PQC_Worker", PQC_TASK_STACK_SIZE, 
                            NULL, PQC_TASK_PRIORITY, NULL, PQC_TASK_CORE);
  }

  // Processa resultado da verificação PQC
  if (pqcState.isProcessing && pqcState.jobFinished) {
    if (pqcState.result) {
      DynamicJsonDocument doc(JSON_DOC_SIZE);
      DeserializationError error = deserializeJson(doc, pqcState.pendingJsonPayload);
      if (!error) {
        executeCommand(pqcState.pendingCmdStr, doc); 
      } else {
        Serial.println("[ERRO] Falha ao deserializar comando");
        logToMqtt("SYSTEM", "CMD_ERROR", "ERROR", "JSON_PARSE_FAIL");
      }
    } else {
          logToMqtt("HACKER", "ATTACK", "BLOCKED", "BAD_SIG_OR_TS");
      Serial.println("[AVISO] Tentativa de ataque bloqueada");
    }
    nowMs = millis();
    pqcState.hasPendingCommand = false;
    pqcState.isProcessing = false; 
  }

  // Processa entrada do teclado
  char key = keypad.getKey();
  
  // Máquina de estados do sistema
  if (systemState.currentState == STATE_IDLE) {
    // Verifica leitura de RFID
    if (rfid.PICC_IsNewCardPresent() && rfid.PICC_ReadCardSerial()) {
       String uid = "";
       for (byte i = 0; i < rfid.uid.size; i++) { 
           if (rfid.uid.uidByte[i] < 0x10) uid += "0";
           uid += String(rfid.uid.uidByte[i], HEX); 
       } 
       uid.toUpperCase();
       
      Serial.printf("[INFO] UID lido: %s\n", uid.c_str());
       logToMqtt("SYSTEM", "RFID_READ", "DETECTED", uid); 
       
      systemState.currentScannedUID = uid; 
      systemState.pendingUserIndex = findUserIndex(uid);
      systemState.currentState = STATE_WAIT_PASS; 
      systemState.stateTimer = nowMs;
      systemState.inputBuffer = "";
      
      lcd.clear(); 
      lcd.print("Tag Lido"); 
      lcd.setCursor(0, 1); 
      lcd.print("Senha: ");
      
      rfid.PICC_HaltA(); 
      rfid.PCD_StopCrypto1();
    }
    
    // Processa entrada TOTP direta
    if (key) {
       if (key == '#') { 
        lcd.clear(); 
        lcd.print("Validando...");
        if (!checkTOTP(systemState.inputBuffer)) {
          denyAccess("INV_TOTP", "UNKNOWN"); 
       }
      } else if (key == '*') {
        resetToIdle();
      } else { 
        systemState.inputBuffer += key; 
        lcd.clear(); 
        lcd.print("COD: " + systemState.inputBuffer); 
      }
    }
  }
  else if (systemState.currentState == STATE_WAIT_PASS) {
    // Timeout para entrada de senha
    if (nowMs - systemState.stateTimer > STATE_TIMEOUT_PASSWORD_MS) {
      denyAccess("TIMEOUT", "UNKNOWN");
    }
    
    if (key) {
      if (key == '#') {
        // Verifica senha
        if (systemState.pendingUserIndex != -1 && 
            systemState.inputBuffer == users[systemState.pendingUserIndex].fixedPass) {
          grantAccess(users[systemState.pendingUserIndex].nome, "RFID_PASS");
        } else {
          String reason = (systemState.pendingUserIndex != -1) ? "WRONG_PASS" : "UNKNOWN_TAG";
          denyAccess(reason, "AUTH_FAIL");
        }
      } else if (key == '*') {
        resetToIdle();
      } else { 
        systemState.inputBuffer += key; 
        lcd.setCursor(7, 1); 
        for(int i = 0; i < systemState.inputBuffer.length(); i++) {
          lcd.print("*"); 
        }
      }
    }
  }
  else if (systemState.currentState == STATE_ACCESS_GRANTED) {
    // Timeout para estado de acesso concedido
    if (nowMs - systemState.stateTimer > STATE_TIMEOUT_ACCESS_GRANTED_MS) {
      resetToIdle();
  }
}
  else if (systemState.currentState == STATE_ACCESS_DENIED) {
    // Timeout para estado de acesso negado
    if (nowMs - systemState.stateTimer > STATE_TIMEOUT_ACCESS_DENIED_MS) {
      resetToIdle();
    }
  }
  
  // Pequeno delay para evitar sobrecarga
  delay(10);
}
