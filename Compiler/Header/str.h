#pragma once

#include <stdint.h>

typedef struct {
	char* Content;
	size_t Count;
	size_t Capacity;
} Guck_String;

Guck_String Guck_String_Convert(const char* c_string);

void Guck_String_AppendChar(Guck_String* this, char c);

void Guck_String_AppendCString(Guck_String* this, const char* c_string);

void Guck_String_AppendString(Guck_String* this, Guck_String* other);

void Guck_String_Free(Guck_String* this);