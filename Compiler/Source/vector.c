#include "../Header/vector.h"

Guck_Vector Guck_Vector_Init(size_t init_capacity, size_t item_size)
{
	Guck_Vector vector;

	vector.Capacity = init_capacity;
	vector.ItemSize = item_size;
	vector.Count = 0;
	vector.Content = malloc(init_capacity * item_size);

	return vector;
}

bool Guck_Vector_PushBack(Guck_Vector* this, void* item)
{
	if (this->Capacity < this->Count + 1)
	{
		void* new_content = malloc(this->Capacity * 2 * this->ItemSize);
		
		if (new_content == NULL)
			return false;

		memcpy(new_content, this->Content, this->Count * this->ItemSize);

		free(this->Content);

		this->Content = new_content;
		this->Capacity *= 2;
	}

	memcpy((uint8_t*)this->Content + this->Count * this->ItemSize, item, this->ItemSize);
	this->Count++;

	return true;
}

void Guck_Vector_Free(Guck_Vector* this)
{
	free(this->Content);
}

void Guck_Vector_Pop(Guck_Vector* this, size_t amount)
{
	this->Count -= amount;

	if (this->Count < 0)
		this->Count = 0;
}

Guck_ArenaVector Guck_ArenaVector_Init(size_t item_size, Guck_Arena* arena)
{
	Guck_ArenaVector vector;

	vector.ItemSize = item_size;
	vector.Count = 0;
	vector.CurrentArena = arena;
	vector.Content = arena->Current;

	return vector;
}

bool Guck_ArenaVector_PushBack(Guck_ArenaVector* this, void* item)
{
	if (!Guck_Arena_Bump(this->CurrentArena, this->ItemSize))
		return false;

	memcpy((uint8_t*)this->Content + this->Count * this->ItemSize, item, this->ItemSize);
	this->Count++;
	return true;
}

void Guck_ArenaVector_Pop(Guck_ArenaVector* this, size_t amount)
{
	if (this->Count < amount)
	{
		this->Count = 0;
		return;
	}

	this->Count -= amount;
}