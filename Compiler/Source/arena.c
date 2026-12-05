#include "../Header/arena.h"

#define ALIGN_UP(value, alignment) (((value) + (alignment) - 1) & ~((alignment) - 1))

Guck_Arena Guck_Arena_Init(size_t capacity)
{
	Guck_Arena arena;

	arena.Block = (void*)malloc(capacity);
	arena.Current = arena.Block;
	arena.LastSize = 0;
	arena.Capacity = capacity;
	arena.Used = 0;

	return arena;
}

void Guck_Arena_Free(Guck_Arena* this)
{
	free(this->Block);
}

bool Guck_Arena_Bump(Guck_Arena* this, size_t amount)
{
	if (this == NULL)
		return false;
	if (this->Capacity - this->Used < amount)
		return false;

	this->Current = (void*)((uint8_t*)this->Current + amount);
	this->Used += amount;

	return true;
}

bool Guck_Arena_FreeLast(Guck_Arena* this)
{
	if (this->LastSize == 0)
		return false;

	this->Current = (void*)((uint8_t*)this->Current - this->LastSize);
	this->Used -= this->LastSize;
	this->LastSize = 0;

	return true;
}

void* Guck_Arena_Alloc(Guck_Arena* this, size_t amount, size_t alignment)
{
	uintptr_t current = (uintptr_t)this->Current;
	uintptr_t aligned;

	if (alignment == 1)
	{
		aligned = current;
	}
	else 
	{
		aligned = ALIGN_UP(current, alignment);
	}

	size_t padding = aligned - current;

	if (padding + amount + this->Used > this->Capacity)
		return NULL;

	this->Current = (void*)((uint8_t*)this->Current + amount + padding);
	this->Used += amount + padding;

	return (void*)aligned;
}