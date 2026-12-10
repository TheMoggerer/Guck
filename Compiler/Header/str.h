#pragma once

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#include <stdio.h>
#include "../Header/arena.h"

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

Guck_String Guck_String_Copy(Guck_String* this);

typedef struct {
	char* Content;
	size_t Count;
	Guck_Arena* CurrentArena;
} Guck_ArenaString;

Guck_ArenaString Guck_ArenaString_Convert(const char* c_string, Guck_Arena* arena);

bool Guck_ArenaString_AppendChar(Guck_ArenaString* this, char c);

bool Guck_ArenaString_AppendCString(Guck_ArenaString* this, const char* c_string);

bool Guck_ArenaString_AppendString(Guck_ArenaString* this, Guck_String* other);

bool Guck_ArenaString_AppendArenaString(Guck_ArenaString* this, Guck_ArenaString* other);

Guck_ArenaString Guck_ArenaString_Copy(Guck_ArenaString* this);

typedef struct {
	char* Content;
	size_t Count;
} Guck_StringView;

Guck_StringView Guck_StringView_RefCString(const char* c_string);

Guck_StringView Guck_StringView_RefString(Guck_String* string);

Guck_StringView Guck_StringView_RefArenaString(Guck_ArenaString* string);

bool Guck_StringView_Compare(Guck_StringView this, Guck_StringView other);

void Guck_String_AppendArenaString(Guck_String* this, Guck_ArenaString* other);