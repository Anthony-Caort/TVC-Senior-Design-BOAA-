/*
 * IMU.h
 *
 *  Created on: Nov 18, 2026
 *      Author: cooke
 */

#ifndef INC_IMU_H_
#define INC_IMU_H_

#include "main.h"
/*
 * Defines for registers
 *
 *	1: Initialization registers
 *		DEVICE_CONFIG     -> Enable soft reset for sanity check
 *		FIFO_CONFIG       -> Stream-to-FIFO mode
 *		SIGNAL_PATH_RESET -> Flushes FIFO
 *		PWR_MGMT0         -> Leave the temp on (makes our lives easier) and turn on the gyroscope and accelerometer
 *		FIFO_CONFIG1      -> Turn on reading temp, gyro, and acceleraton
 *		WHO_AM_I          -> Reading a value, and if it's 0x47 that means we are reading right and its most certainly an IMU, might be redundant
 *	2: Registers in use while running :D
 */

#define DEVICE_CONFIG	   0x11 // Used to reset
#define FIFO_CONFIG        0x16
#define SIGNAL_PATH_RESET  0x4B // flushes previous FIFO data
#define PWR_MGMT0          0x4E // turning on accelerometer and gyroscope
#define GYRO_CONFIG0       0x4F // Scales how much dps we read and odr for gyro, probably not gonna use but good to keep for debugging
#define ACCEL_CONFIG0      0x50 // Pretty much the same thing as the gyro but for acceleration, same purpose as well
#define FIFO_CONFIG1       0x5F
#define WHO_AM_I           0x75 // identity register
#define INTF_CONFIG0       0x4C // disable I2C just in case it messes with

// --------------------------------

#define FIFO_COUNTH        0x2E // reads the FIFO buffer to show the available bytes in there
#define FIFO_DATA          0x30 // read port
#define REG_BANK_SEL       0x76 // selects the register bank, we usually stay in bank 0 but here just in case we want to implement other registers and stuff

// ---------------------------------

// Other needed defines and spi

extern SPI_HandleTypeDef hspi1; // makes writing the functions easier aka less data types needed to pass

#define FIFO_Packet_Size     16 // The amount of BYTES, not bits, in the packet
#define Accel_Sensitivity  2048 // to correspond with 16gs
#define Gyro_Sensitivity   16.4 // to correspond with 2000dps
#define to_rads          0.0174 // this is pi / 180 to convert from degrees to rads
#define gravity             9.8 // to convert into m/s^2

typedef struct{
	int16_t  accel_x;
	int16_t  accel_y;
	int16_t  accel_z;

	int16_t  gyro_x;
	int16_t  gyro_y;
	int16_t  gyro_z;

	int8_t   raw_temp; // keeping the temperature values just makes things convenient when retrieving the packets, we really don't have to touch this value
	uint16_t timestamp;
} IMU_packet_t;

/*
 * You might be asking why do we need to keep track of the status and I have two reasons:
 * 	1: Debugging in the future will be so much easier since the header byte for the FIFO packet tells us a lot about the current read
 * 	2: Dealing with watermarks sounds like the opposite of fun and this is a single byte to deal with so its much easier
 */
typedef enum {FIFO_GOOD, FIFO_NO_DATA, FIFO_MISSING_ACCEL, FIFO_MISSING_GYRO, FIFO_MISSING_BOTH} FIFO_Status_t;


//TODO: change the read and write functions to incorporate adjustable cs pins when we get the magnetometer .. maybe
void IMU_write(uint8_t reg, uint8_t new_val);
uint8_t IMU_read(uint8_t reg);
void IMU_burst_read(uint8_t reg, uint16_t read_length, uint8_t* read_buffer);

void IMU_init(); // might change back to void, might change to the HAL_STATUSTypeDef
FIFO_Status_t IMU_FIFO_read(IMU_packet_t* current_read);

int16_t combine_bytes(int8_t data1, int8_t data2);// purely just because the accelerometer and gyro need to combine bytes like this 6 times for every fifo call
void IMU_flush();// More intuitive to call a "flush" function than a raw imu_write call

#endif /* INC_IMU_H_ */
