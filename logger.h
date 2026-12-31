#include "codec.h"
#include "datahandler.h"
#include "receiver.h"
#include "core.h"

#ifndef LOGGER_H
#define LOGGER_H

void log_codec_operation(codec_operation_type operation);

void log_data_operation(data_operation_type operation);

void log_core_operation(core_operation_type operation);

void log_text(const char * text);
void log_text_n(const char * text);

void reset_log();

#endif