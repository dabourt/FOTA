#ifndef OTA_H_
#define OTA_H_

#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include "ota_config.h"
#include "usart.h"
#include "crc.h"

#define OTA_OK		0u
#define OTA_NOK		1u

typedef uint8_t OTA_StdReturn;

extern char ota_buf[256];

OTA_StdReturn OTA_init (void);
OTA_StdReturn OTA_connection(void);
OTA_StdReturn OTA_printf (const char *, ...);
OTA_StdReturn OTA_read_massage (char *buf);
OTA_StdReturn OTA_read_massage_until (char *, char terminator);
OTA_StdReturn OTA_read_massage_in_hex (char *buf);

uint8_t hex_to_byte(uint8_t h_nibble, uint8_t l_nibble);


#endif