#ifndef SREC_LINE_H
#define SREC_LINE_H

#include <stdint.h>

typedef enum{
	LINE_INCOMPLETE = 0,
	LINE_READY,
	LINE_ERROR
}LineStatus_t;

typedef enum{
	S32_WAIT_START = 0,
	S32_GOT_S,
	S32_GOT_DATA,
	S32_IGNORE_DATA
}RxState_t;

static volatile RxState_t state = S32_WAIT_START;

typedef struct{
	char *buf;
	uint32_t maxLen;
	uint32_t index;
}SrecLineCtx_t;


void SrecLine_Init(SrecLineCtx_t *ctx, char *buffer, uint32_t bufSize);

LineStatus_t SrecLine_Feed(SrecLineCtx_t *ctx, uint8_t ch);
#endif
