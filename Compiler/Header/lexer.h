#pragma once

#include "token.h"
#include "str.h"

typedef struct {
	Guck_StringView Source;
	size_t Index;
	uint64_t Line;
	uint64_t Column;
} Guck_Lexer;

char Guck_Lexer_Peek(Guck_Lexer* this);
char Guck_Lexer_PeekAhead(Guck_Lexer* this);
bool Guck_Lexer_Advance(Guck_Lexer* this);

GUCK_TOKENTYPE Guck_Lexer_GetKeyword(Guck_StringView str);
GUCK_TOKENTYPE Guck_Lexer_GetSymbol(char c);
GUCK_TOKENTYPE Guck_Lexer_GetNum(Guck_StringView str);
bool Guck_Lexer_IsWhitespace(char c);
// Assumes the lexer's index starts after the first quote.
void Guck_Lexer_GetString(Guck_Lexer* lexer, Guck_ArenaString* string);

Guck_Token Guck_Lexer_GetNextToken(Guck_Lexer* this, Guck_Arena* arena);