#include <stdlib.h>
#include <stdint.h>

// This is a simple custom modbus codec, it's not fully modbus, but it will help rover team to have something structured for sensors
//What this code will do exactly?
//it will encode and decode data it gets
// all data for inner use is an array of values (bytes), not simmilar to modbus encoded message

// codec is only shared code between pc and Arduino, for obvious reason

uint16_t calculate_modbus_crc(const uint8_t *data, int length) //code from medium article
{
    uint16_t crc = 0xFFFF; // Initial value for Modbus CRC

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

    crc = ((crc & 0xFF) << 8) | ((crc >> 8) & 0xFF);

    return crc;
}

