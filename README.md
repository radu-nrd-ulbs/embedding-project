# STM32 I2C Master-Slave Communication Architecture

## Project Overview
This project consists of two STM32G0B1RE Nucleo boards communicating over the I2C protocol. One board acts as the **Master** (initiating clock and transfers), and the other acts as the **Slave** (listening and responding to the Master's requests).

## Directory Structure
* **MasterProject/**: Contains the logic for the Master board (`i2c_project.c/.h`).
* **SlaveProject/**: Contains the logic for the Slave board (`i2c_slave.c/.h`).

## System Workflow
The communication is entirely **Interrupt-Driven (Asynchronous)**. This means the CPU is not blocked waiting for bytes to transfer; instead, hardware peripherals take care of shifting bits, and the CPU only intervenes via Callbacks when a frame completes.

### Step-by-Step Transaction:
1. **Trigger (Master)**: You press the EXTI Blue Button on the Master board.
2. **Write Command (Master -> Slave)**:
   * Master builds a 2-byte payload: `[Command_Register (0x00), Target_State (0x01 or 0x00)]`.
   * Master transmits this using `HAL_I2C_Master_Transmit_IT`.
3. **Command Processing (Slave)**:
   * Slave's Address Match callback triggers (`HAL_I2C_AddrCallback`). It configures hardware to listen for 2 bytes.
   * Slave receives the bytes and triggers `HAL_I2C_SlaveRxCpltCallback`.
   * Slave evaluates the packet: if `target_reg == REG_CMD`, toggles its local Green LED, limits the state in `REG_STATUS`, and logs to the terminal.
4. **Interrogation / Pointer Setup (Master -> Slave)**:
   * When Master's TX completes, `HAL_I2C_MasterTxCpltCallback` triggers.
   * Master initiates a new transmission to set the Slave's memory pointer to `STATUS_REGISTER (0x01)`. It also sends a dummy payload byte to fulfill the Slave's strict 2-byte expectation.
5. **Acknowledge Interrogation (Slave)**:
   * Slave Address Match callback triggers again.
   * Slave routing validates the target register, sees `0x01`, and maps its internal `RegisterMap[0x01]` into its 1-byte TxBuffer.
6. **Status Read (Master <- Slave)**:
   * Master initiates `HAL_I2C_Master_Receive_IT` to read 1 byte from the Slave.
   * Slave matches `I2C_DIRECTION_RECEIVE`, pushing the byte down the bus (`HAL_I2C_Slave_Sequential_Transmit_IT`).
7. **Completion (Master)**:
   * Master's `HAL_I2C_MasterRxCpltCallback` fires, reading the returned `0x01` (ON) or `0x00` (OFF) and printing the confirmed state to the terminal.

## Why Design it This Way?
1. **Non-Blocking Code**: `_IT` (Interrupt) functions allow the `while(1)` loop to stay physically empty. Your processor could be put to sleep, run advanced algorithms, or handle displays without `HAL_Delay()` or `HAL_I2C_Master_Transmit` (Polling) freezing execution.
2. **Register Map Architecture**: The Slave mimics a real-world sensor standard (like an MPU6050 accelerometer). By structuring data into virtual "Memory Registers" (`REG_CMD`, `REG_ID`, `REG_STATUS`), the master can dynamically address, read from, or write to distinct memory spaces easily rather than just blindly sending bytes.
3. **Resilience Layers**: Callbacks like `HAL_I2C_ErrorCallback` ensure that if a wire is physically pulled out, the state machines can reset themselves locally and re-arm hardware automatically without crashing into HardFault.