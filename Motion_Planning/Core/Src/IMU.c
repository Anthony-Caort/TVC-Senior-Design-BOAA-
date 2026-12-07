/*
 * IMU.c
 *
 *  Created on: Nov 18, 2026
 *      Author: cooke
 */

#include "IMU.h"

void IMU_write(uint8_t reg, uint8_t new_val){
	// we send an address byte first and then the actual data byte second
	// The first address byte's MSB is 1 for Read and 0 for Write, so we're always going to make the MSB zero in this function

	uint8_t data_packet[2] = {reg & 0x7F, new_val};
	HAL_GPIO_WritePin(SPI1_IMU_CS_GPIO_Port, SPI1_IMU_CS_Pin, GPIO_PIN_RESET);
	HAL_SPI_Transmit(&hspi1, data_packet, 2, HAL_MAX_DELAY);
	HAL_GPIO_WritePin(SPI1_IMU_CS_GPIO_Port, SPI1_IMU_CS_Pin, GPIO_PIN_SET);
}

uint8_t IMU_read(uint8_t reg){
	// almost same idea as IMU_write
	uint8_t data_packet_send[2] = {reg | 0x80, 0x00};
	uint8_t data_packet_receive[2] = {0, 0};

	HAL_GPIO_WritePin(SPI1_IMU_CS_GPIO_Port, SPI1_IMU_CS_Pin, GPIO_PIN_RESET);
	HAL_SPI_TransmitReceive(&hspi1, data_packet_send, data_packet_receive, 2, HAL_MAX_DELAY);
	HAL_GPIO_WritePin(SPI1_IMU_CS_GPIO_Port, SPI1_IMU_CS_Pin, GPIO_PIN_SET);

	return data_packet_receive[1]; // due to the properites of the transmitreceive function, we have to ignore the first byte of the receiving packet
}

void IMU_burst_read(uint8_t reg, uint16_t read_length, uint8_t* read_buffer){
	// This function is mostly just for the FIFO retrieval so it stays as static
	// just long reads basically and inputting it into the read_buffer, cleaner fifo retrieval function with this mini helper function

	uint8_t read_address = reg | 0x80;

	HAL_GPIO_WritePin(SPI1_IMU_CS_GPIO_Port, SPI1_IMU_CS_Pin, GPIO_PIN_RESET);

	HAL_SPI_Transmit(&hspi1, &read_address, 1, HAL_MAX_DELAY);
	HAL_SPI_Receive(&hspi1, read_buffer, read_length, HAL_MAX_DELAY);

	HAL_GPIO_WritePin(SPI1_IMU_CS_GPIO_Port, SPI1_IMU_CS_Pin, GPIO_PIN_SET);
}

int16_t combine_bytes(int8_t data1, int8_t data2){
	return (int16_t)(((uint16_t)data1 << 8 | data2));
}

/*
 * --------------------------------------
 * 	Functions we call in main
 * --------------------------------------
 */

void IMU_init(){
	// under the assumption this is ONLY used at the start and we don't know what state the cs pin is at
	HAL_GPIO_WritePin(SPI1_IMU_CS_GPIO_Port, SPI1_IMU_CS_Pin, GPIO_PIN_RESET);
	HAL_Delay(50);

	IMU_write(DEVICE_CONFIG, 0x01);
	HAL_Delay(5); // needs at least 1ms to reset

	IMU_write(PWR_MGMT0, 0x0F);
	HAL_Delay(5); // needs at least 200 microseconds before any other writes

	IMU_write(FIFO_CONFIG, 0x40);
	IMU_write(FIFO_CONFIG1, 0x0F);
	IMU_write(INTF_CONFIG0, 0x33);


	IMU_write(SIGNAL_PATH_RESET, 0x02);
}

void IMU_flush(){
	IMU_write(SIGNAL_PATH_RESET, 0x02);
}

FIFO_Status_t IMU_FIFO_read(IMU_packet_t* current_read){
	uint8_t FIFO_check[2];

	IMU_burst_read(FIFO_COUNTH, 2, FIFO_check); // we want to do a sanity check if there even is data in the FIFO packet

	uint16_t FIFO_count = FIFO_check[0];
	FIFO_count = (FIFO_count << 8) | FIFO_check[1]; // moves the top bit aka COUNTH value to the actual high end of the check

	// Main reason why we did anything yet, we check the amoutn of bytes there is and if we get less than packet 3 aka 16 bytes, we don't have the right amount of data!
	if (FIFO_count < FIFO_Packet_Size) {return FIFO_NO_DATA;}

	uint8_t read_buffer[FIFO_Packet_Size]; // now we can actually start reading the fifo packet
	IMU_burst_read(FIFO_DATA, FIFO_Packet_Size, read_buffer);

	uint8_t header = read_buffer[0];

	// header checks for possible errors
	if (header & 0x80) {return FIFO_NO_DATA;}
	if (!(header & 0x40) && !(header & 0x20)) {return FIFO_MISSING_BOTH;}
	if (!(header & 0x40)) {return FIFO_MISSING_ACCEL;}
	if (!(header & 0x20)) {return FIFO_MISSING_GYRO;}

	// Now at this point we should know our data is good and can start inputting it

	// these are raw readings and very very wrong for acceleration
	current_read->accel_x = combine_bytes(read_buffer[1], read_buffer[2]);
	current_read->accel_y = combine_bytes(read_buffer[3], read_buffer[4]);
	current_read->accel_z = combine_bytes(read_buffer[5], read_buffer[6]);

	current_read->accel_x = (current_read->accel_x / Accel_Sensitivity);
	current_read->accel_y = (current_read->accel_y / Accel_Sensitivity);
	current_read->accel_z = (current_read->accel_z / Accel_Sensitivity);

	// these are also raw gyro readings and need to be converted
	current_read->gyro_x = combine_bytes(read_buffer[7], read_buffer[8]);
	current_read->gyro_y = combine_bytes(read_buffer[9], read_buffer[10]);
	current_read->gyro_z = combine_bytes(read_buffer[11], read_buffer[12]);

	current_read->gyro_x = (current_read->gyro_x / Gyro_Sensitivity);
	current_read->gyro_y = (current_read->gyro_y / Gyro_Sensitivity);
	current_read->gyro_z = (current_read->gyro_z / Gyro_Sensitivity);

	current_read->raw_temp = read_buffer[13];

	uint16_t temp_time = read_buffer[14];
	current_read->timestamp = (temp_time << 8) | read_buffer[15];

	return FIFO_GOOD;
}
