#pragma once

#include <stdint.h>
#include "str.h"

#define GUCK_TOKENTYPE uint64_t

typedef struct {
	GUCK_TOKENTYPE Type;
	uint64_t Line;
	uint64_t Column;
	Guck_StringView Data;
} Guck_Token;

typedef struct {
	Guck_Token* Content;
	size_t Count;
	size_t Capacity;
} Guck_TokenVector;

Guck_TokenVector Guck_TokenVector_Init(size_t init_capacity);

void Guck_TokenVector_Append(Guck_TokenVector* this, Guck_Token item);

void Guck_TokenVector_Free(Guck_TokenVector* this);

typedef enum {
	GUCK_TOKEN_NULLTOKEN,

	GUCK_TOKEN_INTEGER,
	GUCK_TOKEN_FLOAT,
	GUCK_TOKEN_STRING,
	GUCK_TOKEN_CHAR,

	GUCK_TOKEN_IDENTIFIER,

	GUCK_TOKEN_PLUS,
	GUCK_TOKEN_MINUS,
	GUCK_TOKEN_STAR,
	GUCK_TOKEN_SLASH,
	GUCK_TOKEN_EQUALS,
	GUCK_TOKEN_EXCLAMATION,
	GUCK_TOKEN_QUESTION,

	GUCK_TOKEN_FUNC,
	GUCK_TOKEN_IF,
	GUCK_TOKEN_FOR,
	GUCK_TOKEN_RETURN,
	GUCK_TOKEN_IS,
	GUCK_TOKEN_AND,
	GUCK_TOKEN_OR,
	GUCK_TOKEN_NOT,

	GUCK_TOKEN_OPENPAREN,
	GUCK_TOKEN_CLOSEPAREN,
	GUCK_TOKEN_OPENANGLE,
	GUCK_TOKEN_CLOSEANGLE,
	GUCK_TOKEN_OPENBRACE,
	GUCK_TOKEN_CLOSEBRACE,
	GUCK_TOKEN_OPENBRACKET,
	GUCK_TOKEN_CLOSEBRACKET,

	GUCK_TOKEN_SEMICOLON,
	GUCK_TOKEN_COLON,
	GUCK_TOKEN_COMMA,
	GUCK_TOKEN_POINT
} TokenType;