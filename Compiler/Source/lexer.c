#include "../Header/lexer.h"

char Guck_Lexer_Peek(Guck_Lexer* this)
{
	return this->Source.Content[this->Index];
}

char Guck_Lexer_PeekAhead(Guck_Lexer* this)
{
	return this->Source.Content[this->Index + 1];
}

bool Guck_Lexer_Advance(Guck_Lexer* this)
{
	if (this->Index + 1 >= this->Source.Count)
		return false;

	this->Index++;

	return true;
}

GUCK_TOKENTYPE Guck_Lexer_GetKeyword(Guck_StringView str)
{
	if (Guck_StringView_Compare(str, Guck_StringView_RefCString("return")))
		return GUCK_TOKEN_RETURN;
	
	return GUCK_TOKEN_NULLTOKEN;
}

GUCK_TOKENTYPE Guck_Lexer_GetSymbol(const char c)
{
	switch (c)
	{
	case '+': return GUCK_TOKEN_PLUS;
	case '-': return GUCK_TOKEN_MINUS;
	case ';': return GUCK_TOKEN_SEMICOLON;
	case '"': return GUCK_TOKEN_DQUOTE;
	case '\'': return GUCK_TOKEN_SQUOTE;
	}
	
	return GUCK_TOKEN_NULLTOKEN;
}

GUCK_TOKENTYPE Guck_Lexer_GetNum(Guck_StringView str)
{
	if (str.Count == 0)
		return GUCK_TOKEN_NULLTOKEN;
	bool is_int = true;
	for (size_t i = 0; i < str.Count; i++)
	{
		if ((str.Content[i] < '0' || str.Content[i] > '9') && str.Content[i] != '.')
			return GUCK_TOKEN_NULLTOKEN;
		if (str.Content[i] == '.')
			is_int = false;
	}

	return is_int ? GUCK_TOKEN_INTEGER : GUCK_TOKEN_FLOAT;
}

bool Guck_Lexer_IsWhitespace(char c)
{
	return c == ' ' || c == '\t' || c == '\n' || c == '\0';
}

void Guck_Lexer_GetString(Guck_Lexer* lexer, Guck_ArenaString* string)
{
	size_t original_len = string->Count;

	string->Count = 0;

	do {
		if (Guck_Lexer_Peek(lexer) == '"')
			break;
		if (string->Count >= original_len)
		{
			Guck_ArenaString_AppendChar(string, Guck_Lexer_Peek(lexer));
			continue;
		}
		string->Content[string->Count++] = Guck_Lexer_Peek(lexer);
	} while (Guck_Lexer_Advance(lexer));

	Guck_Lexer_Advance(lexer);
}

Guck_Token Guck_Lexer_GetNextToken(Guck_Lexer* lexer, Guck_Arena* arena)
{
	Guck_Token token;
	Guck_ArenaString string;

	token.Type = GUCK_TOKEN_NULLTOKEN; token.Line = 0; token.Column = 0;

	string = Guck_ArenaString_Convert("", arena);

	do {
		if (!Guck_Lexer_IsWhitespace(Guck_Lexer_Peek(lexer)))
			Guck_ArenaString_AppendChar(&string, Guck_Lexer_Peek(lexer));

		GUCK_TOKENTYPE symbol = Guck_Lexer_GetSymbol(Guck_Lexer_Peek(lexer));
		if (symbol != GUCK_TOKEN_NULLTOKEN)
		{
			if (symbol == GUCK_TOKEN_DQUOTE)
			{
				Guck_Lexer_Advance(lexer);
				Guck_Lexer_GetString(lexer, &string);
				token.Type = GUCK_TOKEN_STRING;
				token.Data = Guck_StringView_RefArenaString(&string);
				if (lexer->Index + 1 >= lexer->Source.Count)
				{
					lexer->Index++;
				}
				return token;
			}
			if (symbol == GUCK_TOKEN_SQUOTE)
			{
				Guck_Lexer_Advance(lexer);
				string.Content[0] = Guck_Lexer_Peek(lexer);
				string.Count = 1;
				Guck_Lexer_Advance(lexer);
				Guck_Lexer_Advance(lexer);
				token.Type = GUCK_TOKEN_CHAR;
				token.Data = Guck_StringView_RefArenaString(&string);
				if (lexer->Index + 1 >= lexer->Source.Count)
				{
					lexer->Index++;
				}
				return token;
			}
			if (lexer->Index + 1 >= lexer->Source.Count)
			{
				lexer->Index++;
			}
			Guck_Lexer_Advance(lexer);
			token.Type = symbol;
			return token;
		}

		GUCK_TOKENTYPE keyword = Guck_Lexer_GetKeyword(Guck_StringView_RefArenaString(&string));
		if (keyword != GUCK_TOKEN_NULLTOKEN)
		{
			if (lexer->Index + 1 >= lexer->Source.Count) {
				token.Type = keyword;
				return token;
			}
			if (Guck_Lexer_GetSymbol(Guck_Lexer_PeekAhead(lexer)) != GUCK_TOKEN_NULLTOKEN || Guck_Lexer_IsWhitespace(Guck_Lexer_PeekAhead(lexer))) {
				token.Type = keyword;
				Guck_Lexer_Advance(lexer);
				return token;
			}
		}

		GUCK_TOKENTYPE number = Guck_Lexer_GetNum(Guck_StringView_RefArenaString(&string));
		if (number != GUCK_TOKEN_NULLTOKEN)
		{
			if (lexer->Index + 1 >= lexer->Source.Count) {
				token.Type = number;
				token.Data = Guck_StringView_RefArenaString(&string);
				return token;
			}
			if (Guck_Lexer_IsWhitespace(Guck_Lexer_PeekAhead(lexer)) || Guck_Lexer_GetSymbol(Guck_Lexer_PeekAhead(lexer)) != GUCK_TOKEN_NULLTOKEN)
			{
				token.Type = number;
				Guck_Lexer_Advance(lexer);
				token.Data = Guck_StringView_RefArenaString(&string);
				return token;
			}
		}
	} while (Guck_Lexer_Advance(lexer));

	return token;
}