// this is a brain (core) of all program

// slave knows it's sensor codes and vulues from them, it doesn't know what they mean

#include "codec.h"
#include "receiver.h"
#include "datahandler.h"
#include "logger.h"
#include "tests.h"

#include "core.h"

//just struct Slave didn't work and compiler complained about it, so I will use solution from internet
typedef struct 
{
  uint8_t ID;
  uint8_t sensors_amount;
  uint16_t * sensor_codes; //[sensors_amount]
  uint16_t *  last_sensor_reads; //[sensors_amount]<
}Slave;

//project specific
const uint16_t sensor_codes_registers[4] = {30100, 30101, 30102, 30103}; //addresses of sensor codes
const uint16_t sensor_measurments_registers[4] = {30200, 30201, 30202, 30203}; //addresses of sensor measurments
const uint16_t time_on_sensor_update_register = 30001;

const uint16_t update_toggle_coil = 2;
const uint16_t led_toggle_coil = 16;
const uint16_t ID_related_register = 41616; // will be used later, collision prevention will take time

//modbus commands was here, now they live in enum in core.h


int slaves_amount = 5; //for example 5

Slave * slaves;

uint8_t * slave_IDs;

void ini_slaves(uint16_t * IDs, uint16_t amount)
{
  log_core_operation(INITIALISE_SLAVES_BEGIN);

  log_text_n("filling IDs of slaves");

  slaves[amount];
  slave_IDs[amount];

  for(int i = 0; i < amount; i++)
  {
    slave_IDs[i] = IDs[i];
    slaves[i].ID = IDs[i];
  }

  log_text_n("asking slaves about their sensors codes");
  for(int i = 0; i < amount; i++)
  {
    uint8_t * codes;
    codes = ask_slave(slave_IDs[i], read_input_registers, sensor_codes_registers, 10);
  }


  log_core_operation(INITIALISE_SLAVES_FINISH);

  
}

void update_slave_array_all()
{
  log_core_operation(UPDATE_SLAVES_ARRAY);
  for(uint8_t i = 0; i < slaves_amount; i++)
  {
    uint8_t * measurments_8;

    measurments_8 = ask_slave(slave_IDs[i], read_input_registers, sensor_measurments_registers, 10);

    uint16_t * measurments_16;

    for(uint8_t j = 0; j < 4; j++)
    {
      measurments_16[j] = measurments_8[j] << 8 | measurments_8[j+1];
    }

    slaves[i].last_sensor_reads = measurments_16;
  }
}

void get_slave_measurments(slave_ID)
{
  log_core_operation(UPDATE_SLAVE_MEASURMENTS);
  for(int i = 0; i < slaves_amount; i++)
  {
    uint8_t * measurments_8;
    measurments_8 = ask_slave(slave_ID, read_input_registers, sensor_measurments_registers, 10);

    uint16_t * measurments_16;

    for(uint8_t j = 0; j < 4; j++)
    {
      measurments_16[j] = measurments_8[j] << 8 | measurments_8[j+1];
    }

    slaves[slave_ID].last_sensor_reads = measurments_16;

  }
}

void update_slave_amount(int new_slaves_ammount)
{
  if(new_slaves_ammount < slaves_amount)
  {
    log_text_n("CORE: WARNING: slaves value was smaller, some data will be lost");
  }

  //recreate and reset
  slaves_amount = new_slaves_ammount;

  slaves[slaves_amount];

  slave_IDs[slaves_amount];

  log_core_operation(UPDATE_SLAVES_AMOUNT);
}

uint8_t * ask_slave(uint8_t slave_id, modbus_commands command, uint16_t * registers, uint8_t length)
{
  if(command != read_holding_register || command != read_input_registers)
  {
    log_text_n("CORE: ERROR: wrong command");
  }

  uint8_t message[length];
  log_core_operation(ENCODING);
  encode(slave_id, command, registers, message, length);

  //

  return 0;
}



void save_data(uint16_t * sensor_reads, uint16_t * sensor_codes, uint8_t length)
{
  log_core_operation(SAVING);
  save_data_array(sensor_reads, sensor_codes, length);
}

