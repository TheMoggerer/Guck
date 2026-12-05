#pragma once

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

typedef struct {
	void* Block;
	void* Current;
	size_t Capacity;
	size_t LastSize;
	size_t Used;
} Guck_Arena;

Guck_Arena Guck_Arena_Init(size_t capacity);

void Guck_Arena_Free(Guck_Arena* this);

bool Guck_Arena_Bump(Guck_Arena* this, size_t amount);

void* Guck_Arena_Alloc(Guck_Arena* this, size_t amount, size_t alignment);

bool Guck_Arena_FreeLast(Guck_Arena* this);