#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "codec.h"
#include "datahandler.h"
#include "logger.h"

void generate_test_data(uint16_t * array, int amount) //randomly generatas values
{
    for (int i = 0; i < amount; i++) {
        uint16_t random_value = rand() % 65536; // Generate a random value between 0 and 65535
        array[i] = random_value;
    }
}

void codec_tests()
{
  int amount_of_sensors = 5; // Test number of sensors
  int message_length = 1 + 1 + amount_of_sensors * 2 + 2; // (id + function_code) + sensor_data + crc

  uint8_t message[message_length];

  uint8_t id = 0x12;
  uint8_t function_code = 0x04;

  uint16_t sensor_data[amount_of_sensors];
  generate_test_data(sensor_data, amount_of_sensors);

  message[0] = id;
  message[1] = function_code;

  //fill the message array with data
  int j = 0;
  for (int i = 2; i < message_length - 2; i++) {
    //I had several issus with this part, it skipped parts of data, now I know how to make these things

    message[i] = (sensor_data[j] >> 8) & 0xFF; // High byte of sensor data
    i++;
    message[i] = sensor_data[j] & 0xFF; // Low byte of sensor data
    j++;
        
  }

  uint16_t crc = calculate_modbus_crc((uint8_t *)message, message_length - 2);
  printf("Calculated CRC (Big endian): %04X\n",  ((crc & 0xFF) << 8) | ((crc >> 8) & 0xFF));
  printf("Calculated CRC (Little endian): %04X\n", crc);
    

  //paste crc in message
  message[message_length - 2] = (crc >> 8) & 0xFF;
  message[message_length - 1] = crc & 0xFF;


  printf("Message in hex: ");
  for(int i = 0; i < message_length; i++)
  {
    printf("%02X ", message[i]);
  }
  printf("\n");

  uint8_t encoded_message[message_length];
  encode(id, function_code, sensor_data, encoded_message ,message_length);

  printf("Encoded message in hex: ");
  for(int i = 0; i < message_length; i++)
  {
    printf("%02X ", encoded_message[i]);
  }
  printf("\n");


  bool is_valid = valid_modbus_crc((uint8_t *)encoded_message, message_length);

  printf("Data:\n");
  printf("ID: %02X\n", get_ID(encoded_message));
  printf("Function Code: %02X\n", get_function_code(encoded_message));

  uint16_t extracted_data[(message_length-4)/2];

  extract_data(encoded_message,message_length ,extracted_data);
  for (int i = 0; i < amount_of_sensors; i++) {
    printf("Sensor %d: %04X\n", i + 1, sensor_data[i]);
  }

  printf("extracted sensor data\n");

  for (int i = 0; i < amount_of_sensors; i++) {
    printf("Sensor %d: %04X\n", i + 1, extracted_data[i]);
  }

  printf("CRC: %04X\n", crc);


  printf("CRC Validation: %s\n", is_valid ? "Valid" : "Invalid");

  log_text("====== bit swapped =====\n");
  encoded_message[5] ^= 0x01;

  is_valid = valid_modbus_crc((uint8_t *)encoded_message, message_length);

  printf("Data:\n");
  printf("ID: %02X\n", get_ID(encoded_message));
  printf("Function Code: %02X\n", get_function_code(encoded_message));


  extract_data(encoded_message,message_length ,extracted_data);
  for (int i = 0; i < amount_of_sensors; i++) {
    printf("Sensor %d: %04X\n", i + 1, sensor_data[i]);
  }

  printf("extracted sensor data\n");

  for (int i = 0; i < amount_of_sensors; i++) {
    printf("Sensor %d: %04X\n", i + 1, extracted_data[i]);
  }

  printf("CRC: %04X\n", crc);


  printf("CRC Validation: %s\n", is_valid ? "Valid" : "Invalid");

}

void logger_tests()
{
  //text
  log_text("Exple text\n");

}

void datahandler_tests()
{
  int amount = 10;

  uint16_t sensors[amount];
  uint16_t measurments[amount];

  generate_test_data(sensors, amount);
  generate_test_data(measurments, amount);
  
  log_text("\ntest of data writings\n");
  save_data_array(measurments, sensors, amount);

}


void run_simple_test()
{
  reset_log();
  codec_tests();
  datahandler_tests();
}
