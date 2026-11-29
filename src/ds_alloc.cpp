#include "ds_alloc.h"
#include <cstdlib>

static int fail_after = -1; // -1 = never failed

void *ds_malloc(size_t size)
{
    if(fail_after == 0) return NULL;
    if(fail_after > 0) fail_after--;
    return malloc(size);
}

void ds_malloc_fail_after(int n)
{
    fail_after = n;
}

void ds_malloc_reset()
{
    fail_after = -1;
}

void* ds_realloc(void* ptr, size_t size)
{
    if (fail_after == 0) return NULL;
    if (fail_after > 0) fail_after--;
    return realloc(ptr, size);
}