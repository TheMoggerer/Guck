#pragma once

#include "token.h"
#include "str.h"

typedef struct {
	Guck_StringView Source;
	size_t Index;
} Guck_Lexer;

char Guck_Lexer_Peek(Guck_Lexer* this);
bool Guck_Lexer_Advance(Guck_Lexer* this);

Guck_Token Guck_Lexer_GetNextToken(Guck_Lexer* this, Guck_Arena* arena);