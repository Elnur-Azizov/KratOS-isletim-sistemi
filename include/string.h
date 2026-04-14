#ifndef STRING_H
#define STRING_H

#include "types.h"

size_t kstrlen(const char* s);
int kstrcmp(const char* a, const char* b);
void kmemset(void* dest, uint8_t value, size_t count);
void kmemcpy(void* dest, const void* src, size_t count);

#endif
