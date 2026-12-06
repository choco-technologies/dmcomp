/**
 * @file dmcomp_alloc.c
 * @brief The memory of dmcomp_deflate(): malloc and free, unless the program defines its own dmcomp_malloc/dmcomp_free
 *
 * These are weak: a system with a heap of its own (DMOD: Dmod_Malloc, which charges the memory to its owner) defines the two
 * functions and they win; the library itself does not know about it. A file of its own, so that a program that defines both
 * never links the references to malloc.
 */
#include <stdlib.h>
#include "dmcomp.h"

#if defined(__GNUC__) || defined(__clang__)
#   define DMCOMP_WEAK  __attribute__((weak))
#else
#   define DMCOMP_WEAK
#endif

DMCOMP_WEAK void* dmcomp_malloc( size_t size )
{
    return malloc( size );
}

DMCOMP_WEAK void dmcomp_free( void* memory )
{
    free( memory );
}
