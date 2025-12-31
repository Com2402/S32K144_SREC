#ifndef SREC_PARSER_H
#define SREC_PARSER_H

#include <stdint.h>

typedef enum {
    SREC_OK = 0,
    SREC_ERROR
} SrecStatus_t;

typedef enum {
    ST_START = 0,
    ST_TYPE,
    ST_COUNT,
    ST_ADDRESS,
    ST_DATA,
    ST_CHECKSUM,
    ST_VERIFY
} ParserState_t;

SrecStatus_t Srec_ParseLine(const char *line);

#endif
