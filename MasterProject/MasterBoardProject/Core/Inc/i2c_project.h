/*
 * i2c_project.h
 *
 *  Created on: May 31, 2026
 *      Author: radu_
 */

#ifndef INC_I2C_PROJECT_H_
#define INC_I2C_PROJECT_H_

	#include <stdint.h>
	#include "main.h"
	#include <string.h>

	#define SLAVE_ADDR (0x2A << 1)
	#define STATUS_REGISTER 0x01
	#define COMMAND_REGISTER 0x02

	typedef enum __MasterState_t{
		MASTER_IDLE,
		MASTER_WRITING_CMD,
		MASTER_SENDING_REG_ADDR,
		MASTER_READING_STATUS
	} MasterState_t;


	typedef enum __LedState_t{
		LED_OFF = 0x00,
		LED_ON = 0x01
	} LedState_t;



	typedef struct __i2c_project{

		MasterState_t MasterState;
		LedState_t CurrentLedState;
		LedState_t TargetLedState;
		uint8_t TxBuffer[2];
		uint8_t RxBuffer[1];

		void (*PrintToTerminal)(char* msg);


	}I2C_Project;

	void I2C_Project_Init(I2C_Project* obj, void (*print_func)(char*));
	void I2C_Project_Toggle_Current_Led_State(I2C_Project* obj);
	void I2C_Project_Toggle_Target_Led_State(I2C_Project* obj);
	void I2C_Project_Build_Command_Toggle_Led(I2C_Project* obj);
	void I2C_Project_Build_Command_Ask_To_Read_Status_Reg(I2C_Project* obj);
	void I2C_Project_Build_Command_Read_From_Slave(I2C_Project* obj);

#endif /* INC_I2C_PROJECT_H_ */

