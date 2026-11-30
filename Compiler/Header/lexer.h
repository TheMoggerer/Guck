#pragma once

#include "token.h"
#include "str.h"

typedef struct {
	Guck_String Source;
	size_t Index;
} Guck_Lexer;

char Guck_Lexer_Peek(Guck_Lexer* this);
void Guck_Lexer_Advance(Guck_Lexer* this);