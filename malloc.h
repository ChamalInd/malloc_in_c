#ifndef MYMALLOC_H
#define MYMALLOC_H

#include <stdio.h>
#include <stdint.h>

#define MEMORY_SIZE 25000
#define PAD_SIZE        8
#define FREE            0
#define ALLOCATED       1

typedef struct 
{
	int allocated;   // 4 bytes 
	int size;        // 4 bytes
} Header;

void* MyMalloc(size_t size);
void MyFree(void* pointer);

#endif
