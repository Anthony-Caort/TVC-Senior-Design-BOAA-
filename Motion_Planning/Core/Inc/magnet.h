/*
 * magnet.h
 *
 *  Created on: Dec 1, 2026
 *      Author: cooke
 */

#ifndef INC_MAGNET_H_
#define INC_MAGNET_H_

#include "main.h"

// A lot of stuff written here is in similar fashion to IMU.h, if there's questions NOT answered here
// it's most likely answered in IMU.h, mainly because I wrote it first

/*
 *
 * Register Defines:
 *
 *	1: Initialization Registers
 *		CHIP_ID: should always return 0x32, only returns such things if POWER is bit0 is enabled
 *		POWER:   soft reset occurs when bit 7 and bit 1 is 1, also set bit 0 to 1, 0x43
 *		OP_MODE: not in use right now but its good to have for later
 *
 *	2: Registers in use while running
 *
 *  Note: **I'm** naming these because most don't have actual names, just so I can actually know what registers I'm using
 *  	  0x40 -> 0x4A registers are READ-ONLY, for future note if i forget, which i wont be too surprised
 *
 */

#define CHIP_ID 0x40
#define POWER   0x4B
#define OP_MODE 0x4C

// ------------------------

#define MAG_X_HIGH  0x43
#define MAG_X_LOW   0x42 // dont read or use bit 2-0
#define MAG_Y_HIGH  0x45
#define MAG_Y_LOW   0x44 // dont read or use bits 2-0
#define MAG_Z_HIGH  0x47
#define MAG_Z_LOW	0x46 // dont read or use bit 0
#define RHALL_HIGH  0x49
#define RHALL_LOW   0x48 // dont read or use bit 1-0

// the low byte reads all have a "self test" flag always set to 1, currently idfk how i should use that so im gonna ignore that

// ------------------------

extern SPI_HandleTypeDef hspi1;

typedef struct{
	int16_t raw_mag_x;
	int16_t raw_mag_y;
	int16_t raw_mag_z;
	int16_t rhall;

	int16_t mag_x;
	int16_t mag_y;
	int16_t mag_z;
} MAG_packet_t;

typedef enum{MAG_GOOD, MAG_OUT_OF_SYNC} MAG_Status_t;

void magnet_write(uint8_t reg, uint8_t new_val);
uint8_t magnet_read(uint8_t reg);
void magnet_burst_read(uint8_t reg, uint16_t read_length, uint8_t* read_buffer);
int16_t combine_mag_bytes(int8_t data1, int8_t data2);

// Later for magnet_init I want to make it int, but for testing purposes and to make my life easier
// Its void, manually testing id reading for now
void magnet_init();
MAG_Status_t MAG_raw_packet_read(MAG_packet_t* current_read);


#endif /* INC_MAGNET_H_ */
