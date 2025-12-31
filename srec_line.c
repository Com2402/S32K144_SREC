#include "srec_line.h"

void SrecLine_Init(SrecLineCtx_t *ctx, char *buffer, uint32_t bufSize){
	ctx->buf = buffer;
	ctx->maxLen = bufSize;
	ctx->index = 0;
}

LineStatus_t SrecLine_Feed(SrecLineCtx_t *ctx, uint8_t ch){

	if(ctx->index >= ctx->maxLen - 1){
		ctx->index = 0;
		return LINE_ERROR;
	}

	ctx->buf[ctx->index++] = (char)ch;

	if (ch == '\n' || ch == '\r'){
	        ctx->buf[ctx->index] = '\0';
	        ctx->index = 0;
	        return LINE_READY;
	}
    return LINE_INCOMPLETE;
}
