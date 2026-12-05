#include "../Header/lexer.h"

char Guck_Lexer_Peek(Guck_Lexer* this)
{
	return this->Source.Content[this->Index];
}

bool Guck_Lexer_Advance(Guck_Lexer* this)
{
	if (this->Index + 1 >= this->Source.Count)
		return false;

	return true;
}

Guck_Token Guck_Lexer_GetNextToken(Guck_Lexer* this, Guck_Arena* arena)
{
	Guck_Token token;

	token.Type = 0;
	token.Line = 0;
	token.Column = 0;

	return token;
}