#include "codec.h"

#ifndef LOGGER_H
#define LOGGER_H

void log_codec_operation(codec_operation_type operation);

void log_text(const char * text);

void reset_log();

#endif