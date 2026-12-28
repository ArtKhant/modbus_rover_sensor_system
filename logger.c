#include <stdio.h> //it also works with files? 0_o     cool

#include "codec.h"
#include "datahandler.h"
#include "receiver.h"
#include "core.h"

#include "logger.h"

// codec related logs
void(codec_operation_type operation)
{
  FILE * log;

  log = fopen("log.txt", "a");

  fprintf(log, "===================\nCODEC:\n===================\n");
  fprintf(log, "operation: ");

  switch (expression) // looks good
  {
    case GOT_MESSAGE: fprintf(log, "message recieved\n"); break;
    case CRC_FAILURE: fprintf(log, "CRC check\nERROR: CRC failed\n"); break;
    case EXTRACT_ID: fprintf(log, "ID extracted\n"); break;
    case EXTRACT_FUNCTION: fprintf(log, "Function extracted\n"); break;
    case EXTRACT_DATA: fprintf(log, "DATA extracted\n"); break;
    default: fprintf(log, "______\nWARNING: uncnown operation\n"); break;
  }

  fclose(log);
}

//additional data
void(char * text, int text_lenght)
{
  
}