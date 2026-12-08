#include "../Header/str.h"

Guck_String Guck_String_Convert(const char* c_string)
{
	Guck_String str;
	size_t len = strlen(c_string);
	str.Capacity = len;
	str.Count = len;
	str.Content = (char*)malloc(str.Capacity);
	if (str.Content == NULL) return str;
	memcpy(str.Content, c_string, str.Count);

	return str;
}

void Guck_String_AppendChar(Guck_String* this, char c)
{
	if (this->Capacity - 1 <= this->Count)
	{
		size_t new_capacity = this->Capacity + this->Capacity / 2;
		char* new_content = (char*)malloc(sizeof(char) * new_capacity);
		if (new_content == NULL) return;
		memcpy(new_content, this->Content, this->Count);
		free(this->Content);
		this->Content = new_content;
		this->Capacity = new_capacity;
	}
	this->Content[this->Count++] = c;
}

void Guck_String_AppendCString(Guck_String* this, const char* c_string)
{
	size_t len = strlen(c_string);
	size_t new_capacity = len + this->Count;
	char* new_content = (char*)malloc(sizeof(char) * new_capacity);
	if (new_content == NULL) return;
	
	memcpy(new_content, this->Content, this->Count);
	memcpy(new_content + this->Count, c_string, len);

	free(this->Content);
	this->Content = new_content;
	this->Capacity = new_capacity;
	this->Count += len;
}

void Guck_String_AppendString(Guck_String* this, Guck_String* other)
{
	size_t new_capacity = this->Count + other->Count;
	char* new_content = (char*)malloc(sizeof(char) * new_capacity);
	if (new_content == NULL) return;
	
	memcpy(new_content, this->Content, this->Count);
	memcpy(new_content + this->Count, other->Content, other->Count);

	free(this->Content);
	this->Content = new_content;
	this->Capacity = new_capacity;
	this->Count = new_capacity;
}

void Guck_String_Free(Guck_String* this)
{
	free(this->Content);
}

Guck_String Guck_String_Copy(Guck_String* this)
{
	Guck_String str;

	str.Capacity = this->Capacity;
	str.Count = this->Count;
	str.Content = (char*)malloc(sizeof(char) * str.Capacity);

	memcpy(str.Content, this->Content, str.Capacity);

	return str;
}

Guck_ArenaString Guck_ArenaString_Convert(const char* c_string, Guck_Arena* arena)
{
	Guck_ArenaString str;
	size_t len = strlen(c_string);
	str.Count = len;
	str.Content = (char*)Guck_Arena_Alloc(arena, str.Count, 1);
	str.CurrentArena = arena;
	if (str.Content == NULL) return str;
	memcpy(str.Content, c_string, str.Count + len);

	return str;
}

bool Guck_ArenaString_AppendChar(Guck_ArenaString* this, char c)
{
	if (!Guck_Arena_Bump(this->CurrentArena, 1)) return false;

	this->Content[this->Count++] = c;

	return true;
}

bool Guck_ArenaString_AppendCString(Guck_ArenaString* this, const char* c_string)
{
	size_t len = strlen(c_string);
	if (!Guck_Arena_Bump(this->CurrentArena, len)) return false;

	memcpy(this->Content + this->Count, c_string, len);
	this->Count += len;

	return true;
}

bool Guck_ArenaString_AppendString(Guck_ArenaString* this, Guck_String* other)
{
	if (!Guck_Arena_Bump(this->CurrentArena, other->Count)) return false;

	memcpy(this->Content + this->Count, other->Content, other->Count);
	this->Count += other->Count;

	return false;
}

bool Guck_ArenaString_AppendArenaString(Guck_ArenaString* this, Guck_ArenaString* other)
{
	if (!Guck_Arena_Bump(this->CurrentArena, other->Count)) return false;

	memcpy(this->Content + this->Count, other->Content, other->Count);
	this->Count += other->Count;

	return false;
}

Guck_ArenaString Guck_ArenaString_Copy(Guck_ArenaString* this)
{
	Guck_ArenaString str;

	str.CurrentArena = this->CurrentArena;
	str.Count = this->Count;
	str.Content = (char*)Guck_Arena_Alloc(str.CurrentArena, str.Count, 1);

	memcpy(str.Content, this->Content, str.Count);

	return str;
}

Guck_StringView Guck_StringView_RefString(Guck_String* string)
{
	Guck_StringView view;

	view.Content = string->Content;
	view.Count = string->Count;

	return view;
}

Guck_StringView Guck_StringView_RefArenaString(Guck_ArenaString* string)
{
	Guck_StringView view;

	view.Content = string->Content;
	view.Count = string->Count;

	return view;
}

void Guck_String_AppendArenaString(Guck_String* this, Guck_ArenaString* other)
{
	size_t new_capacity = this->Count + other->Count;
	char* new_content = (char*)malloc(sizeof(char) * new_capacity);
	if (new_content == NULL) return;

	memcpy(new_content, this->Content, this->Count);
	memcpy(new_content + this->Count, other->Content, other->Count);

	free(this->Content);
	this->Content = new_content;
	this->Capacity = new_capacity;
	this->Count = new_capacity;
}

bool Guck_StringView_Compare(Guck_StringView this, Guck_StringView other)
{
	if (this.Count != other.Count)
		return false;

	for (size_t i = 0; i < this.Count; i++)
	{
		if (this.Content[i] != other.Content[i])
			return false;
	}

	return true;
}

Guck_StringView Guck_StringView_Convert(const char* c_string)
{
	Guck_StringView str;
	size_t len = strlen(c_string);
	str.Count = len;
	str.Content = (char*)malloc(str.Count);
	if (str.Content == NULL) return str;
	memcpy(str.Content, c_string, str.Count);

	return str;
}