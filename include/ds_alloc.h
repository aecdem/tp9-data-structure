#pragma once
#include <cstddef>

void* ds_malloc(size_t size);
void ds_malloc_fail_after(int n);
void ds_malloc_reset();
void* ds_realloc(void* ptr, size_t size);