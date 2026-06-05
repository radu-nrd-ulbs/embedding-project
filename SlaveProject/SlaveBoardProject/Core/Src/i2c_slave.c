/*
 * i2c_slave.c
 *
 * Created on: Jun 5, 2026
 * Author: radu_
 */

#include "i2c_slave.h"

extern I2C_HandleTypeDef hi2c1;

void I2C_Slave_Init(I2C_Slave_Node* obj, void (*print_func)(char*)) {
    /* Populate the memory registers with basic defaults */
    obj->RegisterMap[REG_ID]     = DEVICE_ID_VALUE; // ID Register = 0xAB
    obj->RegisterMap[REG_STATUS] = SLAVE_LED_OFF;   // Status Register = 0x00
    obj->RegisterMap[REG_CMD]    = SLAVE_LED_OFF;   // Command Register = 0x00

    obj->RxBuffer[0] = 0;
    obj->RxBuffer[1] = 0;
    obj->TxBuffer[0] = 0;

    obj->PrintToTerminal = print_func;
}

void I2C_Slave_Handle_Address_Match(I2C_Slave_Node* obj, uint8_t transfer_direction) {
    if (transfer_direction == I2C_DIRECTION_TRANSMIT) {
        /* Master intends to WRITE to the slave. Set up an asynchronous sequential listen */
        HAL_I2C_Slave_Sequential_Receive_IT(&hi2c1, obj->RxBuffer, 2, I2C_FIRST_FRAME);
    }
    else {
        /* Master intends to READ from the slave (Interrogation Phase) */
        uint8_t targeted_register = obj->RxBuffer[0];

        /* Validate and route the memory register requested by Master */
        if (targeted_register < REG_MAP_SIZE) {
            obj->TxBuffer[0] = obj->RegisterMap[targeted_register];
        } else {
            obj->TxBuffer[0] = 0xFF; // Fallback error value for out-of-bounds address request
        }

        /* Flush the byte down the bus wires inside the final frame wrapper */
        HAL_I2C_Slave_Sequential_Transmit_IT(&hi2c1, obj->TxBuffer, 1, I2C_LAST_FRAME);
    }
}

void I2C_Slave_Process_Received_Data(I2C_Slave_Node* obj) {
    uint8_t target_reg  = obj->RxBuffer[0];
    uint8_t payload_val = obj->RxBuffer[1];

    /* Verify if the master specifically updated the LED command register */
    if (target_reg == REG_CMD) {
        obj->RegisterMap[REG_CMD] = payload_val;

        if (payload_val == SLAVE_LED_ON) {
            HAL_GPIO_WritePin(LED_GREEN_GPIO_Port, LED_GREEN_Pin, GPIO_PIN_SET);
            obj->RegisterMap[REG_STATUS] = SLAVE_LED_ON;
            obj->PrintToTerminal("[Slave Log] Master Write Request -> Green LED turned ON!");
        } else {
            HAL_GPIO_WritePin(LED_GREEN_GPIO_Port, LED_GREEN_Pin, GPIO_PIN_RESET);
            obj->RegisterMap[REG_STATUS] = SLAVE_LED_OFF;
            obj->PrintToTerminal("[Slave Log] Master Write Request -> Green LED turned OFF!");
        }
    }

    /* Re-arm the non-blocking hardware listener */
    HAL_I2C_EnableListen_IT(&hi2c1);
}

void I2C_Slave_Acknowledge_Transmit_Complete(I2C_Slave_Node* obj) {
    obj->PrintToTerminal("[Slave Log] Interrogation complete. Piped register data back to Master.");

    /* Re-arm the non-blocking hardware listener */
    HAL_I2C_EnableListen_IT(&hi2c1);
}
