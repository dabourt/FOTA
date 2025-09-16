#include "ota.h"

char ota_buf[256];


OTA_StdReturn OTA_init (void) {

	MX_USART1_UART_Init();
	MX_CRC_Init();

	return OTA_OK;
}

OTA_StdReturn OTA_connection(void) {
	uint8_t ret = OTA_NOK;
	
	OTA_printf("2$C\0");
	
	OTA_read_massage(ota_buf);
	
	if(strncmp(&ota_buf[1], "$C0", ota_buf[0] - '0') == 0) {
		ret = OTA_OK;
		memset(ota_buf, '\0', 100);
	}

	return ret;
}

OTA_StdReturn OTA_printf (const char * format, ...) {
	OTA_StdReturn ret = OTA_NOK;
	char Messsage[100] = {0};
	va_list args;
	/* Enables access to the variable arguments */
	va_start(args, format);
	/* Write formatted data from variable argument list to string */
	vsprintf(Messsage, format, args);
	
	ret = HAL_UART_Transmit(OTA_SERIAL_COM, (uint8_t *)Messsage, sizeof(Messsage), HAL_MAX_DELAY);
	
	va_end(args);
	return ret;
}

OTA_StdReturn OTA_read_massage_until (char *buf, char terminator) {
	uint8_t ret = OTA_NOK;
	uint8_t i = 0;
	do{	
		ret = HAL_UART_Receive(OTA_SERIAL_COM, (uint8_t *)&buf[i++], 1, HAL_MAX_DELAY);
	}while((buf[i-1] != terminator) && (buf[i-1] != '\0'));
	
	buf[i-1] = '\0';
	
	
	return ret;
}

OTA_StdReturn OTA_read_massage (char *buf) {
	uint8_t ret = OTA_NOK;
	
	/* Read the data length byte as the first byte */
	ret = HAL_UART_Receive(OTA_SERIAL_COM, (uint8_t *)&buf[0], 1, HAL_MAX_DELAY);
	/* Read the auther data */
	if(ret == HAL_OK) {
		ret = HAL_UART_Receive(OTA_SERIAL_COM, (uint8_t *)&buf[1], buf[0]-'0', buf[0] - '0');
		if(ret == HAL_OK){
			ret = OTA_OK;
		}
		else {
			ret = OTA_NOK;
		}
	}
	else { }
	/* CRC Check */
	
	return ret;
}

OTA_StdReturn OTA_read_massage_in_hex (char *buf) {
	uint8_t ret = OTA_NOK;
	uint8_t len;
	/* Read the data length byte as the first byte */
	ret = HAL_UART_Receive(OTA_SERIAL_COM, (uint8_t *)&buf[0], 2, HAL_MAX_DELAY);
	len = hex_to_byte(buf[0], buf[1]);	
	/* Read the auther data */
	if(ret == HAL_OK) {
		ret = HAL_UART_Receive(OTA_SERIAL_COM, (uint8_t *)&buf[2], len*2, len*2);
		if(ret == HAL_OK) {
			ret = OTA_OK;
		}
		else {
			ret = OTA_NOK;
		}
	}
	else { }
	/* CRC Check */
	
	return ret;
}

uint8_t hex_to_byte(uint8_t h_nibble, uint8_t l_nibble) {
	if(h_nibble >= 'a') {
		h_nibble = h_nibble - 97 + 10;
	}
	else if (h_nibble >= '0'){
		h_nibble -= '0'; 
	}
	else {  }
	
	if(l_nibble >= 'a') {
		l_nibble = l_nibble - 97 + 10;
	}
	else if (l_nibble >= '0'){
		l_nibble -= '0'; 
	}
	else {  }     
	
	uint8_t ret_byte = (h_nibble << 4) | l_nibble;
	return ret_byte;
}
