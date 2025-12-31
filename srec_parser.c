#include "srec_parser.h"
#include <string.h>

static int Hex_to_4bit(char c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
}

static int Hex_to_byte(const char *p)
{
    int high = Hex_to_4bit(p[0]);
    int low = Hex_to_4bit(p[1]);
    if (high < 0 || low < 0){
    	return -1;
    }
    return (high << 4) | low;
}

static int Convert_type(char type)
{
    switch (type) {
    case '0': return 2;
    case '1': return 2;
    case '2': return 3;
    case '3': return 4;
    case '7': return 4;
    case '8': return 3;
    case '9': return 2;
    default:  return -1;
    }
}


SrecStatus_t Srec_ParseLine(const char *line)
{
	ParserState_t st = ST_START;
    int idx = 0;
    int byte_count = 0;
    int addr_len = 0;
    int data_len = 0;
    uint8_t sum = 0;
    int b;

	if(line == NULL){
		return SREC_ERROR;
	}
	while(1){
		switch(st)
		{
		case ST_START:
			if (line[0] != 'S') {
			    return SREC_ERROR;
			}
			idx++;
			st = ST_TYPE;
			break;
		case ST_TYPE:
			addr_len = Convert_type(line[idx]);
			if (addr_len < 0){
                return SREC_ERROR;
			}
			idx++;
			st = ST_COUNT;
			break;
		case ST_COUNT:
			b = Hex_to_byte(&line[idx]);
			if (b < 0) {
				return SREC_ERROR;
			}
			byte_count = b;
			sum += (uint8_t)b;
			idx += 2;
			st = ST_ADDRESS;
			break;
		case ST_ADDRESS:
			for(int i = 0; i < addr_len; i++){
				b = Hex_to_byte(&line[idx]);
				if (b < 0){
					return SREC_ERROR;
				}
				sum += (uint8_t)b;
				idx += 2;
			}
			data_len = byte_count - addr_len - 1;
			if (data_len < 0){
				return SREC_ERROR;
			}
			st = ST_DATA;
			break;
		case ST_DATA:
			 for (int i = 0; i < data_len; i++) {
			   b = Hex_to_byte(&line[idx]);
			   if (b < 0)
			   {
			     return SREC_ERROR;
			   }
			     sum += (uint8_t)b;
			     idx += 2;
			 }
			 st = ST_CHECKSUM;
			 break;
		case ST_CHECKSUM:
			b = Hex_to_byte(&line[idx]);
			if(b < 0){
				return SREC_ERROR;
			}
			sum += (uint8_t)b;
			st = ST_VERIFY;
			break;
		case ST_VERIFY:
		    if ((sum & 0xFF) != 0xFF){
		    	return SREC_ERROR;
		    }
		    return SREC_OK;

	    default:
		    return SREC_ERROR;

		}
	}
}
