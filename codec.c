
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// This is a simple custom modbus codec, it's not fully modbus, but it will help rover team to have something structured for sensors
//What this code will do exactly?
//it will encode and decode data it gets
// all data for inner use is an array of values (bytes), not simmilar to modbus encoded message

// codec is only same (identical) file between pc and Arduino, obviously

//Codec will only make crc related part

uint16_t calculate_modbus_crc(const uint8_t *data, int length) //code is same for all articles about crc for modbus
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

    crc = ((crc & 0xFF) << 8) | ((crc >> 8) & 0xFF); // little endian

    return crc;
}

bool validate_modbus_crc(const uint8_t *message, int length)
{
    if (length < 2) {
        return false; // Not enough data to contain CRC
    }

    uint16_t received_crc = (message[length - 2] << 8) | message[length - 1]; //swapping data
    uint16_t calculated_crc = calculate_modbus_crc(message, length - 2);

    return received_crc == calculated_crc;
}


//I don't think I need more checks, this system will be used only by inner functions, so idiot here is only one XD

uint16_t generate_test_data(int amount_of_sensors) //randomly generatas values
{
    for (int i = 0; i < amount_of_sensors; i++) {
        uint16_t random_value = rand() % 65536; // Generate a random value between 0 and 65535
        printf("Sensor %d: %04X\n", i + 1, random_value);
    }
}

int main()
{
    int amount_of_sensors = 5; // Test number of sensors
    int message_length = 1 + amount_of_sensors + 1; // (id + function_code) + sensor_data + crc

    uint16_t message[message_length];

    uint8_t id = 0x12;
    uint8_t function_code = 0x04;
    uint16_t sensor_data[amount_of_sensors] = generate_test_data(amount_of_sensors);
    uint16_t crc = calculate_modbus_crc((uint8_t *)message, message_length - 2);

    bool is_valid = validate_modbus_crc((uint8_t *)message, message_length);

    printf("Data:\n");
    printf("ID: %02X\n", id);
    printf("Function Code: %02X\n", function_code);
    for (int i = 0; i < amount_of_sensors; i++) {
        printf("Sensor %d: %04X\n", i + 1, sensor_data[i]);
    }
    printf("CRC: %04X\n", crc);

    printf("CRC Validation: %s\n", is_valid ? "Valid" : "Invalid"); //try to write more of this checks, if/else is too simple and boring, switich too
    return 0;
}