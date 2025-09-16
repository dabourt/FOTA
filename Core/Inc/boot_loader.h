#ifndef BOOT_LOADER_H_
#define BOOT_LOADER_H_

#include "stm32f4xx_hal.h"
#include "ota.h"
#include "crc.h"

#define BL_OK						0u
#define BL_NOK					1u

#define CRC_ENGINE_OBJ  &hcrc


/* Bootloader Version MACROS */
#define BL_VERSION_ID					1
#define BL_VERSION_MAJOR			0
#define BL_VERSION_MINOR			0

/* Bootloader CMD Support */
#define BL_GET_VERSION_CMD				1
#define BL_GET_DEVICE_ID_CMD			2
#define BL_ERASE_SECTORS_CMD			3
#define BL_ERASE_USR_APP_CMD      4
#define BL_BURN_NEW_BIN_CMD       5


typedef uint8_t BL_StdReturn;
typedef void (*pMainApp)(void);
typedef void (*Jump_Ptr)(void);

void BL_listen (void);

#endif /* BOOT_LOADER_H_ */