#ifndef _COMMON_H
#define _COMMON_H


#include <Arduino.h>
#include <stdbool.h>
#include <stdint.h>   // IWYU pragma: export
#include <cstdint>    // IWYU pragma: export
#include <stdio.h>    // IWYU pragma: export
#include <stddef.h>
#include <string.h>   // IWYU pragma: export
#include "WString.h"  // IWYU pragma: export
#include <LittleFS.h> // IWYU pragma: export
#include <WiFi.h>     // IWYU pragma: export


#define KHZ					1000UL
#define MHZ					1000000UL

#define FALSE				0
#define TRUE				1

#define BYTE_LSB			0x01
#define BYTE_MSB			0x80

#define LOW_BYTE(b)			(*((uint8_t*)&(b)+0))
#define HIGH_BYTE(b)		(*((uint8_t*)&(b)+1))
#define LOW_WORD(x)			(*((uint16_t*)&(x)+0))
#define HIGH_WORD(x)		(*((uint16_t*)&(x)+1))
#define BYTE(x,n)			(*((uint8_t*)&(x)+n))

#define HEX_ENCODE(d)		(((d)<10?('0'-0):('A'-10))+(d))
#define HEX_DECODE(h)		((h)<='9'?((h)-'0'):(((h)&(~('a'-'A')))-'A'+10))

#define delay_ms(x)			vTaskDelay(pdMS_TO_TICKS(x))

#if defined(ESP8266) && !defined(ESP_OK)
#define ESP_OK				0
#endif

#ifdef ESP8266
#define ESP8266_OTA_OFFSET	0x1000
#define ESP8266_OTA_ALIGN	0xFFFFF000
#endif


#endif