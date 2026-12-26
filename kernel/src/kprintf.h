#include<stddef.h>
#ifndef KPRINTF_H
#define KPRINTF_H

size_t kscanf(char *buffer, size_t size);
void kprintf(const char *format, ...);

#endif
