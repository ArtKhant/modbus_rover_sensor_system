#include <stdio.h> //it also works with files? 0_o     cool

#include "codec.h"
#include "datahandler.h"
#include "receiver.h"
#include "core.h"

#include "logger.h"


void log_codec_operation(codec_operation_type operation)
{
  FILE * log;

  log = fopen("log/log.txt", "a");

  fprintf(log, "CODEC: ");
  fprintf(log, "operation: ");

  switch (operation) // looks good
  {
    case GOT_MESSAGE: fprintf(log, "message recieved\n"); break;
    case CHECK_CRC: fprintf(log, "CRC check\n"); break;
    case CRC_FAILURE: fprintf(log, "ERROR: CRC failure - data damaged\n"); break;
    case CRC_GOOD: fprintf(log, "CRC Passes\n"); break;
    case EXTRACT_ID: fprintf(log, "ID extracted\n"); break;
    case EXTRACT_FUNCTION: fprintf(log, "Function extracted\n"); break;
    case EXTRACT_DATA: fprintf(log, "DATA extracted\n"); break;
    case ENCODE_MESSAGE: fprintf(log, "message encoded\n"); break;
    default: fprintf(log, "WARNING: uncnown operation\n"); break;
  }

  fclose(log);
}

//datahandler related operations
void log_data_operation(data_operation_type operation)
{
  FILE * log;

  log = fopen("log/log.txt", "a");

  fprintf(log, "DATA HANDLER: ");
  fprintf(log, "operation: ");

  switch (operation) // looks good
  {
    case GOT_DATA: fprintf(log, "data recieved\n"); break;
    case START_WRITING: fprintf(log, "start writing measurments\n"); break;
    case ENTITY_WRITTEN: fprintf(log, "measurment written\n"); break;
    case FINISH_WRITING: fprintf(log, "all measurment are written down\n"); break;
    default: fprintf(log, "WARNING: uncnown operation\n"); break;
  }

  fclose(log);
}

void log_core_operation(core_operation_type operation)
{
  FILE * log;

  log = fopen("log/log.txt", "a");

  fprintf(log, "CORE: ");
  fprintf(log, "operation: ");

  switch (operation) // looks good
  {
    case CORE_SEND_REQUEST: fprintf(log, "request sended\n"); break;
    case GOT_INFO: fprintf(log, "data recieved\n"); break;
    case ENCODING: fprintf(log, "encoding message -> codec\n"); break;
    case DECODING: fprintf(log, "decoding messsage -> codec\n"); break;
    case SAVING: fprintf(log, "data saving asked -> data handler\n"); break;
    case FLAGGING: fprintf(log, "slave flagged\n"); break;
    case UPDATE_SLAVES_ARRAY: fprintf(log, "array of slaves is updated\n"); break;
    case UPDATE_SLAVE_MEASURMENTS: fprintf(log, "measurments of slave are updated\n"); break;
    case UPDATE_SLAVES_MEASURMENTS: fprintf(log, "measurments of slaves are updated\n"); break;
    case UPDATE_SLAVES_AMOUNT: fprintf(log, "amount of slaves is updated\n"); break;
    case INITIALISE_SLAVES_BEGIN: fprintf(log, "slaves initialisation starts\n"); break;
    case INITIALISE_SLAVES_FINISH: fprintf(log, "slaves are initialised\n"); break;
    default: fprintf(log, "WARNING: uncnown operation\n"); break;
  }

  fclose(log);
}


//additional data
void log_text(const char * text)
{
  FILE * log;

  log = fopen("log/log.txt", "a");
  
  fprintf(log, text);
  
  fclose(log);
}

void log_text_n(const char * text)
{
  FILE * log;

  log = fopen("log/log.txt", "a");
  
  fprintf(log, text);
  fprintf(log, "\n");
  
  fclose(log);
}

void reset_log()
{
  FILE * log;

  log = fopen("log/log.txt", "w");

  fclose(log);
}