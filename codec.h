#include <stdint.h>
#include <stdbool.h>

#ifndef CODEC_H
#define CODEC_H

//I never made codes, so these will suck, or maybe not
typedef enum
{
  GOOD   = 0xF0,
  FAILURE = 0xFF,

} message_check_result;

// this is for logger, even if I won't write it due to submittion.
typedef enum
{
  GOT_MESSAGE       = 0x01,
  CHECK_CRC         = 0x0F,
  CRC_FAILURE       = 0xFF,
  CRC_GOOD          = 0xF0,
  EXTRACT_ID        = 0x08,
  EXTRACT_FUNCTION  = 0x09,
  EXTRACT_DATA      = 0x0A,
  ENCODE_MESSAGE    = 0x0B
} codec_operation_type;

void encode(uint8_t ID, uint8_t function_code, uint16_t * sensor_data, uint8_t * message, uint8_t message_length);

bool valid_modbus_crc(const uint8_t * message, uint8_t length);

uint8_t get_ID(uint8_t * message);

uint8_t get_function_code(uint8_t * message);

void extract_data(uint8_t * message, uint8_t message_length, uint16_t * sensor_data);

message_check_result check_data(const uint8_t * message, uint8_t length);

//for tests
uint16_t calculate_modbus_crc(const uint8_t *data, uint8_t length);



#endif