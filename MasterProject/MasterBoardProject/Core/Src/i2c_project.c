/*
 * i2c_project.c
 *
 *  Created on: May 31, 2026
 *      Author: radu_
 */

#include "i2c_project.h"

extern I2C_HandleTypeDef hi2c1;


void I2C_Project_Init(I2C_Project* obj, void (*print_func)(char*)){
	obj->MasterState = MASTER_IDLE;
	obj->CurrentLedState = LED_OFF;
	obj->TargetLedState = LED_OFF;

	obj->TxBuffer[1] = 0;
	obj->TxBuffer[0] = 0;
	obj->RxBuffer[0] = 0;

	obj->PrintToTerminal = print_func;
}

void I2C_Project_Toggle_Current_Led_State(I2C_Project* obj){
	if(obj->CurrentLedState == LED_ON){
		obj->CurrentLedState = LED_OFF;
		return;
	}
	obj->CurrentLedState = LED_ON;
}

void I2C_Project_Toggle_Target_Led_State(I2C_Project* obj){
	if(obj->TargetLedState == LED_ON){
		obj->TargetLedState = LED_OFF;
		return;
	}
	obj->TargetLedState = LED_ON;
}

void I2C_Project_Build_Command_Toggle_Led(I2C_Project* obj){
	obj->TxBuffer[0] = COMMAND_REGISTER;
	I2C_Project_Toggle_Target_Led_State(obj);

	obj->TxBuffer[1] = obj->TargetLedState;
	obj->MasterState = MASTER_WRITING_CMD;

	if(obj->TargetLedState == LED_ON)
		obj->PrintToTerminal("[EXTI Button] Requesting LED Command trigger -> Target LED State = ON");
	else
		obj->PrintToTerminal("[EXTI Button] Requesting LED Command trigger -> Target LED State = OFF");

	if (HAL_I2C_Master_Transmit_IT(&hi2c1, SLAVE_ADDR, obj->TxBuffer, 2) != HAL_OK) {
		obj->PrintToTerminal("Error starting I2C TX Interrupt!");
		obj->MasterState = MASTER_IDLE;
	}

}

void I2C_Project_Build_Command_Ask_To_Read_Status_Reg(I2C_Project* obj){
	obj->MasterState = MASTER_SENDING_REG_ADDR;
	obj->TxBuffer[0] = STATUS_REGISTER;
	obj->TxBuffer[1] = 0x00; /* Send a dummy byte to fulfill Slave's 2-byte receive expectation */
    HAL_I2C_Master_Transmit_IT(&hi2c1, SLAVE_ADDR, obj->TxBuffer, 2);
}

void I2C_Project_Build_Command_Read_From_Slave(I2C_Project* obj){
	obj->MasterState = MASTER_READING_STATUS;
    HAL_I2C_Master_Receive_IT(&hi2c1, SLAVE_ADDR, obj->RxBuffer, 1);
}

