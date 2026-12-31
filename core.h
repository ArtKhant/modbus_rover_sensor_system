#ifndef CORE_H
#define CORE_H

typedef enum
{
  CORE_SEND_REQUEST         = 0x01,
  GOT_INFO                  = 0x03,
  ENCODING                  = 0x05,
  DECODING                  = 0x09,
  SAVING                    = 0x0F,
  FLAGGING                  = 0x11,
  UPDATE_SLAVES_ARRAY       = 0x13,
  UPDATE_SLAVE_MEASURMENTS  = 0x15,
  UPDATE_SLAVES_MEASURMENTS = 0x17,
  UPDATE_SLAVES_AMOUNT      = 0x19,
  INITIALISE_SLAVES_BEGIN   = 0x21,
  INITIALISE_SLAVES_FINISH  = 0x25
} core_operation_type;

typedef enum
{
  read_coils = 0x01,
  read_descrete_inputs = 0x02,
  read_holding_register = 0x03,
  read_input_registers = 0x04,
  write_coil = 0x05,
  write_register = 0x06
} modbus_commands;
#endif