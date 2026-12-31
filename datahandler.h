#include <stdint.h>

#ifndef DATAHANDLER_H
#define DATAHANDLER_H


typedef enum
{
  GOT_DATA          = 0x01,
  START_WRITING     = 0x02,
  ENTITY_WRITTEN    = 0x04,
  FINISH_WRITING    = 0x08,

  //I'm out of ideas, that's probably all
} data_operation_type;

void save_data_array(uint16_t * data, uint16_t * sensor_codes, uint8_t data_length);


#endif