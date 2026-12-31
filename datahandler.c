//unter dbms 
//use text files to save data

#include <stdint.h>
#include <stdio.h>
#include <time.h>

#include "logger.h"

#include "datahandler.h"

void save_data_array(uint16_t * data, uint16_t * sensor_codes, uint8_t data_length)
{
  FILE * file;
  file = fopen("data/measurements.txt", "a");

  log_data_operation(GOT_DATA);

  time_t timestamp = time(NULL);

  log_data_operation(START_WRITING);

  for(int i = 0; i < data_length; i++)
  {
    uint16_t raw_value = data[i];
    uint16_t sensor_code = sensor_codes[i];

    fprintf(file, "%lld,%d,%d\n", timestamp, sensor_code, raw_value);
    
    //I wanned to paste sensor id in log, but there're too many issues with it, so I'll skip it by now
    log_data_operation(ENTITY_WRITTEN);
  }

  fclose(file);
  log_data_operation(FINISH_WRITING);
}

