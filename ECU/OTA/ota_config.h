#ifndef OTA_CONFIG_H_
#define OTA_CONFIG_H_

#include "usart.h"

#define OTA_RECEIVE_IN_BYTE_REP			1u
#define OTA_RECEIVE_IN_HEX_REP			0u
#define RECEIVE_MODE 								OTA_RECEIVE_IN_HEX_REP


#define OTA_SERIAL_COM	&huart1

#endif /* OTA_CONFIG_H_ */