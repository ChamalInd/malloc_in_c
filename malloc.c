#include "malloc.h"

// memory
static uint8_t memory[MEMORY_SIZE] = {0};
static int initialized = 0;

void* MyMalloc(size_t size)
{
	if (size == 0 || size >= MEMORY_SIZE) return NULL;

	if (!initialized)
	{
		// initializing the memory's first header;
		Header* first = (Header*) memory;
		first->allocated = FREE;
		first->size = MEMORY_SIZE - sizeof(Header);
		initialized = 1;
	}

	// padding the requested size into blocks of 8 bytes
	size_t pad = (PAD_SIZE - size % PAD_SIZE) % PAD_SIZE;
	size_t requiredSpace = size + pad;

	Header* cur = (Header*) memory;
	size_t allocatedSpace = 0;
	int foundSpace = 0;

	// finding the first free memory block with enough size
	while (allocatedSpace < MEMORY_SIZE)
	{
		if (cur->allocated == FREE && (size_t) cur->size >= requiredSpace) 
		{
			foundSpace = 1;
			break;
		}
		allocatedSpace += sizeof(Header) + cur->size;
		cur = (Header*) (memory + allocatedSpace);
	}

	if (foundSpace == 0) return NULL;
	
	if ((size_t) cur->size > requiredSpace)
	{
		size_t remainingSpace = cur->size - requiredSpace - sizeof(Header);
		Header* freeSpace = (Header*) (memory + allocatedSpace + requiredSpace + sizeof(Header));
		freeSpace->allocated = FREE;
		freeSpace->size = remainingSpace;
	}
	
	cur->allocated = ALLOCATED;
	cur->size = requiredSpace;

	return memory + allocatedSpace + sizeof(Header);
	
}

void MyFree(void* pointer)
{
	if (pointer == NULL) return;
	uint8_t* p = (uint8_t*) pointer;

	if (p < memory + sizeof(Header) || p >= (memory + MEMORY_SIZE)) return;
	Header* ptr = (Header*) (p - sizeof(Header));

	if (ptr->allocated != ALLOCATED) return;

	ptr->allocated = FREE;

	// coalesce free blocks
	size_t memorySize = 0;

	while (memorySize + sizeof(Header) <= MEMORY_SIZE)
	{
		Header* cur = (Header*) (memory + memorySize);
		size_t newMemorySize = memorySize + sizeof(Header) + cur->size;

		if (cur->allocated == FREE && newMemorySize + sizeof(Header) <= MEMORY_SIZE)
		{
			Header* next = (Header*) (memory + newMemorySize);
			if (next->allocated == FREE)
			{
				cur->size += sizeof(Header) + next->size;
				continue;
			}
		}
		memorySize = newMemorySize;
	}
	
}
