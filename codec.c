#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "logger.h"

#include "codec.h"
// This is a simple custom modbus codec, it's not fully modbus, but it will help rover team to have something structured for sensors
//What this code will do exactly?
//it will encode and decode data it gets
// all data for inner use is an array of values (bytes), not simmilar to modbus encoded message

// codec is only same (identical) file between pc and Arduino, obviously
//Actually no, logger will 

//Codec will only make crc related part

void encode(uint8_t ID, uint8_t function_code, uint16_t * sensor_data, uint8_t * message, uint8_t message_length)
{
  message[0] = ID;
  message[1] = function_code;

  //fill the message array with data
  uint8_t j = 0;
  for (int i = 2; i < message_length - 2; i++) {
    //I had several issus with this part, it skipped parts of data, now I know how to make these things

    message[i] = (sensor_data[j] >> 8) & 0xFF; // High byte of sensor data
    i++;
    message[i] = sensor_data[j] & 0xFF; // Low byte of sensor data
    j++;
  }

  uint16_t crc = calculate_modbus_crc(message, message_length - 2);

  message[message_length-2] = (crc >>8) & 0xFF;
  message[message_length-1] = crc & 0xFF;
}

uint8_t get_ID(uint8_t * message)
{
  return message[0];
}

uint8_t get_function_code(uint8_t * message)
{
  return message[1];
}

void exctract_data(uint8_t * message, uint8_t message_length, uint16_t * sensor_data)
{
  int j = 0;
  for(int i = 2; i < message_length - 2; i+=2)
  {
    sensor_data[j] = (message[i]<<8) | message[i+1];
    j++;
  }
}

uint16_t calculate_modbus_crc(const uint8_t * data, uint8_t length) //code is same for all articles about modbus crc
{
    uint16_t crc = 0xFFFF;

    for (int i = 0; i < length; i++) {
        crc ^= data[i];
        for (int j = 0; j < 8; j++) {
            if (crc & 0x0001) {
                crc >>= 1;
                crc ^= 0xA001;
            } else {
                crc >>= 1;
            }
        }
    }

    crc = ((crc & 0xFF) << 8) | ((crc >> 8) & 0xFF); // little endian format

    return crc;
}

bool valid_modbus_crc(const uint8_t * message, uint8_t length)
{
  if (length < 2) {
    printf("Error: Message length is too short to contain CRC.\n");
    return false; // Not enough data to contain CRC
  }

  uint16_t received_crc = (message[length - 2] << 8) | message[length - 1];

  uint16_t calculated_crc = calculate_modbus_crc(message, length - 2);

  printf("=============\n");
  printf("message crc: %04X\n", received_crc);
  printf("calculated crc: %04X\n", calculated_crc);
  printf("=============\n");

  return received_crc == calculated_crc;
}

// apperently I need to set what enum I return, not enum as type before function, good to know
message_check_result check_data(const uint8_t * message, uint8_t length)
{
  //check crc
  if(!valid_modbus_crc(message, length))
  {
    return CRC_FAILURE;
  }
  return GOOD;
}