#include "../Header/lexer.h"

char Guck_Lexer_Peek(Guck_Lexer* this)
{
	return this->Source.Content[this->Index];
}

bool Guck_Lexer_Advance(Guck_Lexer* this)
{
	if (this->Index + 1 >= this->Source.Count)
		return false;

	this->Index++;

	return true;
}

GUCK_TOKENTYPE Guck_GetKeyword(Guck_StringView str)
{
	if (Guck_StringView_Compare(str, Guck_StringView_Convert("return")))
		return GUCK_TOKEN_RETURN;
	
	return GUCK_TOKEN_NULLTOKEN;
}

GUCK_TOKENTYPE Guck_GetSymbol(char c)
{
	switch (c)
	{
	case '+': return GUCK_TOKEN_PLUS;
	case '-': return GUCK_TOKEN_MINUS;
	case ';': return GUCK_TOKEN_SEMICOLON;
	}
	
	return GUCK_TOKEN_NULLTOKEN;
}

bool Guck_IsNum(Guck_StringView str)
{
	for (size_t i = 0; i < str.Count; i++)
	{
		if ((str.Content[i] < '0' || str.Content[i] > '9') && str.Content[i] != '.')
			return false;
	}

	return true;
}

// Assumes the lexer's index starts after the first quote.
void Guck_Lexer_GetString(Guck_Lexer* lexer, Guck_Token* token)
{
	
}

Guck_Token Guck_Lexer_GetNextToken(Guck_Lexer* lexer, Guck_Arena* arena)
{
	Guck_Token token;
	Guck_ArenaString string;

	token.Type = GUCK_TOKEN_NULLTOKEN; token.Line = 0; token.Column = 0;

	string = Guck_ArenaString_Convert("", arena);

	do {
		Guck_ArenaString_AppendChar(&string, Guck_Lexer_Peek(lexer));

		GUCK_TOKENTYPE symbol = Guck_GetSymbol(Guck_Lexer_Peek(lexer));
		if (symbol != GUCK_TOKEN_NULLTOKEN)
		{
			token.Type = symbol;
			return token;
		}

		GUCK_TOKENTYPE keyword = Guck_GetKeyword(Guck_StringView_RefArenaString(&string));
		if (keyword != GUCK_TOKEN_NULLTOKEN)
		{
			token.Type = keyword;
			return token;
		}
	} while (Guck_Lexer_Advance(lexer));

	return token;
}