#include "boot_loader.h"
#define FLASH_SECTOR2_BASE_ADDRESS 	0x08008000

/******************************** Global Variables Section ***************************************/
pMainApp ResetHandler_Address;

/******************************** Static Functions Section ***************************************/
static void bl_cmd_response (char * buf);
static void Bootloader_jump_app (void);
static BL_StdReturn bl_get_version (void);
static BL_StdReturn bl_get_device_id (void);
static BL_StdReturn Bootloader_CRC_Verify (uint8_t *pData, uint32_t Data_Len, uint32_t Host_CRC);
static BL_StdReturn Bootloader_erase_sectors(uint8_t sectBegin, uint8_t sectNums);
static BL_StdReturn Bootloader_erase_all_usr_app (void);
static BL_StdReturn Bootloader_burn_new_bin (void);
/******************************* Function Defination Section *************************************/
void BL_listen (void) {
	BL_StdReturn retVal = BL_NOK;
	uint32_t crc_val;
	/* Read Massege in HEX */
	retVal = OTA_read_massage_in_hex(ota_buf);
	
	if(retVal == OTA_OK) {
		/* Marge the first 2 hex to byte */
		ota_buf[0] = hex_to_byte(ota_buf[0], ota_buf[1]);
		/* Marge auther hex two bytes */
		int j = 1;
		for(int i = 2; j <= ota_buf[0]; i+=2, j++) { 
			ota_buf[j] = hex_to_byte(ota_buf[i], ota_buf[i+1]);			
		}
		/* Set unwanted bytes to zero value */
		memset(&ota_buf[ota_buf[0]+1], '\0', ota_buf[0]+1);
		/* Parse the data and crc value ro compare crc */
		crc_val = *((uint32_t *)(&ota_buf[ota_buf[0] - 3]));
		retVal = Bootloader_CRC_Verify((uint8_t *)ota_buf, ota_buf[0]-3, crc_val);
		/* If crc is match parse the data */
		if(retVal == BL_OK)
		{
			if(ota_buf[1] == '$')	// Check cmd massage
			{
				bl_cmd_response (ota_buf);	
			}
			else
			{
				
			}
			/* Clear ota_buf */
			memset(ota_buf, '\0', ota_buf[0]+1);
		}
		else 
		{
			OTA_printf("Data Failed!!");		/* If data corrapted send DF to the host acknowloge */
			memset(ota_buf, '\0', 100);
		}
	}
	else {	}
}

/************************************ Static Function ************************************/
static void bl_cmd_response (char * buf) {
	uint8_t ret;
	if(buf[2] == BL_GET_VERSION_CMD) {
		bl_get_version();
	}
	else if(buf[2] == BL_GET_DEVICE_ID_CMD) {
		bl_get_device_id();
	}
	else if(buf[2] == BL_ERASE_SECTORS_CMD) {
		ret = Bootloader_erase_sectors(buf[3], buf[4]);
		if(ret == BL_OK) {
			OTA_printf("Erase Success");
		}
		else {
			OTA_printf("Erase Faild..try again");
		}
	}
	else if (buf[2] == BL_ERASE_USR_APP_CMD) {
		ret = Bootloader_erase_all_usr_app();
		if(ret == BL_OK) {
			OTA_printf("App Erase Successful");
		}
		else {
			OTA_printf("Erase Faild..try again");
		}
	}
	else if (buf[2] == BL_BURN_NEW_BIN_CMD) {
		Bootloader_burn_new_bin();
	}
	else {
		OTA_printf("This Command not support!!");
	}
}

static BL_StdReturn bl_get_version (void){
	BL_StdReturn retVal = BL_NOK;
	
	retVal = OTA_printf("%d.%d.%d", BL_VERSION_ID, BL_VERSION_MAJOR, BL_VERSION_MINOR);
	return retVal;
}

static BL_StdReturn bl_get_device_id (void) {
	BL_StdReturn retVal = BL_OK;
	char div_id_str[15] = {0};
	char rev_id_str[15] = {0};
	
	if ( (DBGMCU->IDCODE & DBGMCU_IDCODE_DEV_ID) == 0x423) {
		strcpy(div_id_str, "STM32F401xB/C\0");

		if ( (DBGMCU->IDCODE >> 16) == 0x0000) {
			strcpy(rev_id_str, "Revision Z\0");
		}
		else if ( (DBGMCU->IDCODE >> 16) == 0x0001 ) {
			strcpy(rev_id_str, "Revision A\0");
		}
	}
	else if ( (DBGMCU->IDCODE & DBGMCU_IDCODE_DEV_ID) == 0x433 ) {
		strcpy(div_id_str, "STM32F401xD/E\0");
		
		if ( (DBGMCU->IDCODE & DBGMCU_IDCODE_REV_ID) == 0x1000 << 16) {
			strcpy(rev_id_str, "Revision A\0");
		}
		else if ( (DBGMCU->IDCODE & DBGMCU_IDCODE_REV_ID) == (0x1001 << 16) ) {
			strcpy(rev_id_str, "Revision Z\0");
		}
	}
	
	OTA_printf("%s, %s", div_id_str, rev_id_str);

	return retVal;
}

static BL_StdReturn Bootloader_CRC_Verify(uint8_t *pData, uint32_t Data_Len, uint32_t Host_CRC){
	uint8_t CRC_Status = BL_NOK;
	uint8_t Data_Counter = 0;
	uint32_t Data_Buffer = 0;
	uint32_t MCU_CRC_Calculated = 0;		
	/* Calculate CRC32 */
	for(Data_Counter = 0; Data_Counter < Data_Len; Data_Counter++){
		Data_Buffer = (uint32_t)pData[Data_Counter];
		MCU_CRC_Calculated = HAL_CRC_Accumulate(CRC_ENGINE_OBJ, &Data_Buffer, 1);
	}
	/* Reset the CRC Calculation Unit */
  __HAL_CRC_DR_RESET(CRC_ENGINE_OBJ);
	/* Compare the Host CRC and Calculated CRC */
	if(MCU_CRC_Calculated == Host_CRC){
		CRC_Status = BL_OK;
	}
	else{
		CRC_Status = BL_NOK;
	}
	
	return CRC_Status;
}
static void Bootloader_jump_app(void) {
	uint32_t stackLimit = *(uint32_t *) FLASH_SECTOR2_BASE_ADDRESS;
	/* Reset Handler definition function of our main application */
	uint32_t rstHandler = *((volatile uint32_t *)(FLASH_SECTOR2_BASE_ADDRESS + 4));
	
	/* Fetch the reset handler address of the user application */
	ResetHandler_Address = (pMainApp)rstHandler;	
	if(stackLimit != 0xFFFFFFFF) { 
		/* Set Main Stack Pointer */
		__set_MSP(stackLimit);
		
		/* Deinit all module used by bootloader */
		//HAL_CRC_DeInit(&hcrc);
		HAL_RCC_DeInit();
		//HAL_UART_DeInit(OTA_SERIAL_COM);

		/* Call usr application reset handler function */
		ResetHandler_Address();
	}
	else{ }
}

static BL_StdReturn Bootloader_erase_sectors(uint8_t sectBegin, uint8_t sectNums) {
	BL_StdReturn retVal = BL_NOK;
	if((sectBegin + sectNums) <= 8) { 
		FLASH_EraseInitTypeDef flash = {
			.Banks = 1,
			.NbSectors = sectNums,
			.Sector = sectBegin,
			.TypeErase = FLASH_TYPEERASE_SECTORS,
			.VoltageRange = FLASH_VOLTAGE_RANGE_3
		};
		uint32_t err;
		HAL_FLASH_Unlock();
		retVal = HAL_FLASHEx_Erase( &flash, &err);
		HAL_FLASH_Lock();
		if(err == 0xFFFFFFFF){
			retVal = BL_OK;
		}
		else {
			retVal = BL_NOK;
		}
	}
	return retVal;
}

static BL_StdReturn Bootloader_erase_all_usr_app (void) {
	BL_StdReturn retVal = BL_OK;
	
	FLASH_EraseInitTypeDef flash = {
		.Banks = 1,
		.NbSectors = 6,
		.Sector = 2,
		.TypeErase = FLASH_TYPEERASE_SECTORS,
		.VoltageRange = FLASH_VOLTAGE_RANGE_3
	};
	uint32_t err;
	HAL_FLASH_Unlock();
	retVal = HAL_FLASHEx_Erase( &flash, &err);
	HAL_FLASH_Lock();
	if(err == 0xFFFFFFFF){
		retVal = BL_OK;
	}
	else {
		retVal = BL_NOK;
	}
	return retVal;
}
uint32_t binSize;
static BL_StdReturn Bootloader_burn_new_bin (void) {
	BL_StdReturn retVal = BL_OK;
	/*first check the size of bin file and send Ok OR NOK*/
	binSize = *((uint32_t *) &ota_buf[3]);
	OTA_printf("OK");
	/*Recive the binary as batchs each patch >= 100 byte*/
	memset(ota_buf, '\0', ota_buf[0]+1);		// Clean reciving buffer.
	
	retVal = HAL_UART_Receive(OTA_SERIAL_COM, (uint8_t *)&ota_buf[0], 8, 8);
	int j = 0;
	for(int i = 0; j < 4; i+=2, j++) { 
		ota_buf[j] = hex_to_byte(ota_buf[i], ota_buf[i+1]);			
	}
	int lol = 0;
	while (1) {
	HAL_FLASH_Unlock();
	retVal = HAL_FLASH_Program(FLASH_TYPEPROGRAM_HALFWORD , (uint32_t)0x08008000 , lol++);
	//HAL_FLASH_Lock();
	}
	

	return retVal;

}
