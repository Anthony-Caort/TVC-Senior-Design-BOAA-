/*
 * lidar.c
 *
 *  Created on: Nov 30, 2026
 *      Author: cooke
 */

#include "lidar.h"

Lidar_status_t Lidar_write(uint8_t reg, uint8_t* data, uint16_t length){
	// I don't really understand why because this is my first i2c implementation but we have to shift reg by 1 to the right according to many sources, might change back
	// I'm now informed, its to acknowledge the write/read bit,

	if (HAL_I2C_IsDeviceReady(&hi2c1, lidar_id << 1, 3, HAL_MAX_DELAY) == HAL_OK){
		if (HAL_I2C_Mem_Write(&hi2c1, lidar_id << 1, (uint16_t)reg, I2C_MEMADD_SIZE_8BIT, data, length, HAL_MAX_DELAY) == HAL_OK) {
			return LIDAR_GOOD;
		}
	}
	return LIDAR_BAD_READ;
}

Lidar_status_t Lidar_read(uint8_t reg, uint8_t* data, uint16_t length){
	// the format for a read is sending one write call to the sensor, and then reading how many we want
	// ends with a NACK, whatever that means
	// the HAL function does this for us apparently so we just do one call

	if(HAL_I2C_IsDeviceReady(&hi2c1, lidar_id << 1, 3, HAL_MAX_DELAY) == HAL_OK){
		if (HAL_I2C_Mem_Read(&hi2c1, lidar_id << 1, (uint16_t)reg, I2C_MEMADD_SIZE_8BIT, data, length, HAL_MAX_DELAY) == HAL_OK){
			return LIDAR_GOOD;
		}
	}

	return LIDAR_BAD_READ;
}

Lidar_status_t Lidar_read_dist_data(Lidar_packet_t* current_read){
	uint8_t read_buffer [8];
	if (HAL_GPIO_ReadPin(LIDAR_READY_GPIO_Port, LIDAR_READY_Pin) == GPIO_PIN_RESET){
		if (Lidar_read(DIST_LOW, read_buffer, 8) == LIDAR_BAD_READ){return LIDAR_BAD_READ;}

		current_read->distance  = ((uint16_t)read_buffer[1] << 8) | read_buffer[0];
		current_read->amps      = ((uint16_t)read_buffer[3] << 8) | read_buffer[2];
		current_read->timestamp = ((uint16_t)read_buffer[7] << 8) | read_buffer[6];

		if (current_read->amps < amp_threshold || current_read->distance < dist_threshold) {return LIDAR_UNTRUSTWORTHY;}

		return LIDAR_GOOD;
	}
	return LIDAR_NOT_READY;
}

void Lidar_set_id(uint8_t id_val){
	// even though this is super similar to lidar_write, lidar_write and read have a lot of safe guards that require the read
	// this is a more intuitive and easier to call way to setting the id to whatever value we want for later
	HAL_I2C_Mem_Write(&hi2c1, 0x10 << 1, SLAVE_ADDR, I2C_MEMADD_SIZE_8BIT, &id_val, 1, HAL_MAX_DELAY);
}
