/*
 * sensor_testing.h
 *
 *  Created on: Dec 3, 2026
 *      Author: cooke
 */

#ifndef INC_SENSOR_TESTING_H_
#define INC_SENSOR_TESTING_H_

#include "main.h"

// very much a temp file for now, main is getting too clutter
// main will call one of these functions and repeatedly just read data

static void IMU_testing(IMU_packet_t* test_IMU){
	uint8_t test_result = IMU_FIFO_read(test_IMU);
	uint8_t id = IMU_read(WHO_AM_I);
	printf("ID: %d \r\n", id);

	if (id == 71){
		if (test_result){ // doesn't enter here if its good
			printf("Error in reading data: %d \r\n", test_result);
			if (test_result >= 2){
				printf("Pausing to reset . . . \r\n");
				HAL_Delay(200);
				IMU_init();
			}
		}
	else{
		printf("ax=%d ay=%d az=%d gx=%d gy=%d gz=%d\r\n",
				test_IMU->accel_x, test_IMU->accel_y, test_IMU->accel_z,
				test_IMU->gyro_x, test_IMU->gyro_y, test_IMU->gyro_z);
		}
	}
	else {printf("Incorrect ID! \r\n");}
}

static void magnet_testing(MAG_packet_t* test_mag){
	uint8_t test_result = MAG_raw_packet_read(test_mag);
	uint8_t id = magnet_read(CHIP_ID);
	printf("ID: %d \r\n", id);

	if (id){
			if (test_result){ // doesn't enter here if its good
				printf("Error in reading data: %d \r\n", test_result);
//				if (test_result >= 2){
//					printf("Pausing to reset . . . \r\n");
//					HAL_Delay(200);
//					//magnet_init();
//				}
			}
		else{
			printf("raw x=%d raw y=%d raw z=%d rhall=%d\r\n",
					test_mag->raw_mag_x, test_mag->raw_mag_y,
					test_mag->raw_mag_z, test_mag->rhall);
			}
		}
		else {printf("Incorrect ID! \r\n");}
}

static void lidar_testing(Lidar_packet_t* test_lidar){
	uint8_t test_result = Lidar_read_dist_data(test_lidar);

	if (test_result){ // inaccurate or a bad read or not ready
		printf("status: %d \r\n", test_result);
	}
	printf("distance: %dcm, amps: %d, timestamp: %ds \r\n",
			test_lidar->distance, test_lidar->amps, test_lidar->timestamp);
}

#endif /* INC_SENSOR_TESTING_H_ */
