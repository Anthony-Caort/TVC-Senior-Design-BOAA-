/*
 * lidar.h
 *
 *  Created on: Nov 30, 2026
 *      Author: cooke
 */

#ifndef INC_LIDAR_H_
#define INC_LIDAR_H_

#include "main.h"

/*
 *
 * Register Defines:
 *
 *	1: Initialization Registers
 *		REBOOT: Will be it's own call if we need to (like if we read bad packets) since this is a pretty sophisticated
 *				component, to reset you write 0x02 to it
 *		ENABLE: Automatically the LiDAR already automatically turns on
 *				if we ever want to turn it on/off manually its 0x00 and 0x01 respectively
 *		MODE:	We'd probably want continuous ranging mode but we can also set to trig mode
 *				might be useful, 0x00 for continuous and 0x01 for trigger
 *		LOW_POWER: This will mess with the power thingy alan made but I thought to at least define it because there might be times
 *				where we dont have to read and the LiDAR might be very data intensive so it's not a bad idea to have this as an option
 *
 *	2: Registers in use while running
 *		AMP_HIGH/LOW: ima be real im assuming this is reading the amp levels, probably just for debugging uses
 *		TEMP_HIGH/LOW: Also like for amps where I'm assuming its for debugging, i dont think the LiDAR will ever get too hot
 *					   .. hopefully ..
 *		SAVE: A way to save modes and writes from a previous session, so when you turn it back on the configurations stay
 *			  I'm probably gonna fuck it up immensely so I'm personally not gonna use it but it might be helpful
 *
 *		TRIG_ONE_SHOT: If we decide to use trig mode mentioned above, we get the snapshot of data whenever we write 0x01 to this register
 *		SLAVE_ADDR: Acts like chip id but this one is a little wonky. We can set this id ourselves, writing any id from [0x08, 0x77]
 *					Currently trying to find the funniest number to set as an id under lidar_id
 *					**IMPORTANT** every write or read requires a proper slave_addr, so make sure before reading ANY data you call the set id function
 *
 */

#define REBOOT        0x21 // reboot if we want to
#define ENABLE        0x25 // don't think we're going to use this
#define MODE          0x23
#define LOW_POWER     0x28 // huge maybe, will have to talk to alan about power stuff if its even needed

// --------------------------

#define DIST_HIGH     0x01 // in cm, no conversion needed :D
#define DIST_LOW      0x00
#define AMP_HIGH      0x03
#define AMP_LOW       0x02
#define TEMP_HIGH     0x05 // in 0.01 celsius
#define TEMP_LOW      0x04
#define TICK_HIGH 	  0x07 // timestamps
#define TICK_LOW      0x06
#define SLAVE_ADDR    0x22 // kinda like the id

#define SAVE          0x20
#define TRIG_ONE_SHOT 0x24

// ---------------------------

#define lidar_id      0x25

// these thresholds are when the readins start becoming untrustworthy or inaccurate, still "good" reads by definition if we do go under
#define amp_threshold  100
#define dist_threshold  20

extern I2C_HandleTypeDef hi2c1;


typedef struct{
	uint16_t distance; // cm
	uint16_t amps;
	uint16_t timestamp; // s, i think
}Lidar_packet_t;

typedef enum{LIDAR_GOOD, LIDAR_BAD_READ, LIDAR_UNTRUSTWORTHY, LIDAR_NOT_READY} Lidar_status_t;

Lidar_status_t Lidar_write(uint8_t reg, uint8_t* data, uint16_t length);
Lidar_status_t Lidar_read(uint8_t reg, uint8_t* data, uint16_t length);

Lidar_status_t Lidar_read_dist_data(Lidar_packet_t* current_read);
uint8_t retrieve_id();
void Lidar_set_id(uint8_t id_val);

#endif /* INC_LIDAR_H_ */
