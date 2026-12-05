#pragma once

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "arena.h"

typedef struct {
	void* Content;
	size_t Capacity;
	size_t Count;
	size_t ItemSize;
} Guck_Vector;

Guck_Vector Guck_Vector_Init(size_t init_capacity, size_t alignment);

bool Guck_Vector_PushBack(Guck_Vector* this, void* item);

void Guck_Vector_Free(Guck_Vector* this);

void Guck_Vector_Pop(Guck_Vector* this, size_t amount);

typedef struct {
	void* Content;
	Guck_Arena* CurrentArena;
	size_t Count;
	size_t ItemSize;
} Guck_ArenaVector;

Guck_ArenaVector Guck_ArenaVector_Init(size_t item_size, Guck_Arena* arena);

bool Guck_ArenaVector_PushBack(Guck_ArenaVector* this, void* item);

void Guck_ArenaVector_Pop(Guck_ArenaVector* this, size_t amount);