/*
 * magnet.c
 *
 *  Created on: Dec 1, 2026
 *      Author: cooke
 */

#include "magnet.h"

void magnet_write(uint8_t reg, uint8_t new_val){ // its pretty similar to the IMU

	uint8_t data_packet[2] = {reg & 0x7F, new_val};

	HAL_GPIO_WritePin(SPI_MAG_CS_GPIO_Port, SPI_MAG_CS_Pin, GPIO_PIN_RESET);
	HAL_SPI_Transmit(&hspi1, data_packet, 2, HAL_MAX_DELAY);
	HAL_GPIO_WritePin(SPI_MAG_CS_GPIO_Port, SPI_MAG_CS_Pin, GPIO_PIN_SET);
}

uint8_t magnet_read(uint8_t reg){
	uint8_t data_packet_send[2] = {reg | 0x80, 0x00};
	uint8_t data_packet_receive[2] = {0, 0};

	HAL_GPIO_WritePin(SPI_MAG_CS_GPIO_Port, SPI_MAG_CS_Pin, GPIO_PIN_RESET);
	HAL_SPI_TransmitReceive(&hspi1, data_packet_send, data_packet_receive, 2, HAL_MAX_DELAY);
	HAL_GPIO_WritePin(SPI_MAG_CS_GPIO_Port, SPI_MAG_CS_Pin, GPIO_PIN_SET);

	return data_packet_receive[1];
}

void magnet_burst_read(uint8_t reg, uint16_t read_length, uint8_t* read_buffer){
	// This function is mostly just for retreiving the coordinates in each axis

	uint8_t read_address = reg | 0x80;

	HAL_GPIO_WritePin(SPI_MAG_CS_GPIO_Port, SPI_MAG_CS_Pin, GPIO_PIN_RESET);

	HAL_SPI_Transmit(&hspi1, &read_address, 1, HAL_MAX_DELAY);
	HAL_SPI_Receive(&hspi1, read_buffer, read_length, HAL_MAX_DELAY);

	HAL_GPIO_WritePin(SPI_MAG_CS_GPIO_Port, SPI_MAG_CS_Pin, GPIO_PIN_SET);
}

int16_t combine_mag_bytes(int8_t data1, int8_t data2){
	return (int16_t)(((uint16_t)data1 << 8 | data2));
}

// -------------------------------------------------------------------------------

void magnet_init(){

	magnet_write(POWER, 0x01);
	HAL_Delay(10);

	magnet_write(OP_MODE, 0x00);

//	if (magnet_read(CHIP_ID) != 0x32){
//		return MAG_OUT_OF_SYNC;
//	}
//	return MAG_GOOD;
}

MAG_Status_t MAG_raw_packet_read(MAG_packet_t* current_read){

//	if (magnet_read(CHIP_ID) != 0x32){return MAG_OUT_OF_SYNC;}

	current_read->raw_mag_x = combine_mag_bytes(magnet_read(MAG_X_HIGH), magnet_read(MAG_X_LOW));
	current_read->raw_mag_y = combine_mag_bytes(magnet_read(MAG_Y_HIGH), magnet_read(MAG_Y_LOW));
	current_read->raw_mag_z = combine_mag_bytes(magnet_read(MAG_Z_HIGH), magnet_read(MAG_Z_LOW));
	current_read->rhall     = combine_mag_bytes(magnet_read(RHALL_HIGH), magnet_read(RHALL_LOW));

	// because some of the bits on the lower side we're gonna shift them on a different line for readability and for correct data

	current_read->raw_mag_x = current_read->raw_mag_x  >> 3;
	current_read->raw_mag_y = current_read->raw_mag_y  >> 3;
	current_read->raw_mag_z = current_read->raw_mag_z  >> 1; // because of this, z is technically our most detailed read for some reason
	current_read->rhall     = current_read->rhall      >> 2;



	return MAG_GOOD;
}
