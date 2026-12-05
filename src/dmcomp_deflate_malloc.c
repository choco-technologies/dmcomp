/**
 * @file dmcomp_deflate_malloc.c
 * @brief dmcomp_deflate(): the encoder with its work memory from malloc
 *
 * A file of its own, so that a firmware or a module without the standard library, which uses dmcomp_deflate_ws() only, never
 * pulls the reference to malloc out of the static library.
 */
#include <stdlib.h>
#include "dmcomp.h"

int dmcomp_deflate( const void* src, size_t src_size, void* dst, size_t dst_capacity, size_t* out_size, int level )
{
    void* workspace = malloc( dmcomp_deflate_workspace_size() );
    int   result;

    if( workspace == NULL )
    {
        return out_size == NULL ? DMCOMP_ERR_PARAM : DMCOMP_ERR_MEMORY;
    }
    result = dmcomp_deflate_ws( src, src_size, dst, dst_capacity, out_size, level, workspace );
    free( workspace );
    return result;
}
