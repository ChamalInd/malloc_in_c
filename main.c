#include "malloc.h"

int main()
{
	void* ptr = MyMalloc(20);
	printf("%p\n", ptr);
	MyFree(ptr);
	ptr = NULL;
}
