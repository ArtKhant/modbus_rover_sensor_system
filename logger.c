#include <stdio.h> //it also works with files? 0_o     cool

#include "codec.h"
#include "datahandler.h"
#include "receiver.h"
#include "core.h"

#include "logger.h"


// codec related logs
// Maybe using log text in each would be better, I don't know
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

//data related operations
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
//additional data
void log_text(const char * text)
{
  FILE * log;

  log = fopen("log/log.txt", "a");
  
  fprintf(log, text);
  
  fclose(log);
}

void reset_log()
{
  FILE * log;

  log = fopen("log/log.txt", "w");

  fclose(log);
}