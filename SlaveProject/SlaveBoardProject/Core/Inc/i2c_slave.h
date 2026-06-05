/*
 * i2c_slave.h
 *
 * Created on: Jun 5, 2026
 * Author: radu_
 */

#ifndef INC_I2C_SLAVE_H_
#define INC_I2C_SLAVE_H_

#include <stdint.h>
#include <string.h>
#include "main.h"

/* Address Map Definitions (Fulfills Requirements 2 & 3) */
#define SLAVE_OWN_ADDRESS     0x2A
#define REG_ID                0x00
#define REG_STATUS            0x01
#define REG_CMD               0x02

/* Virtual register configuration dimensions */
#define REG_MAP_SIZE          3
#define DEVICE_ID_VALUE       0xAB

typedef enum {
    SLAVE_LED_OFF = 0x00,
    SLAVE_LED_ON  = 0x01
} SlaveLedState_t;

typedef struct __i2c_slave_node {
    /* Virtual Memory Space mapping [ID_Reg, Status_Reg, Cmd_Reg] */
    uint8_t RegisterMap[REG_MAP_SIZE];

    /* Asynchronous transmission caching buffers */
    uint8_t RxBuffer[2];
    uint8_t TxBuffer[1];

    /* Dynamic Output Log Vector Injection */
    void (*PrintToTerminal)(char* msg);
} I2C_Slave_Node;

/* Module API Function Interfaces */
void I2C_Slave_Init(I2C_Slave_Node* obj, void (*print_func)(char*));
void I2C_Slave_Handle_Address_Match(I2C_Slave_Node* obj, uint8_t transfer_direction);
void I2C_Slave_Process_Received_Data(I2C_Slave_Node* obj);
void I2C_Slave_Acknowledge_Transmit_Complete(I2C_Slave_Node* obj);

#endif /* INC_I2C_SLAVE_H_ */
