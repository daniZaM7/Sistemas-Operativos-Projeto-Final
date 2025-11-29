/*
 *  \author 121357, José Penacho
 */

#include "mem.h"
#include "exception.h"

#include <stdio.h>
#include <stdint.h>

namespace group
{
    uint32_t memBiggestFreeBlock()
    {
        /* Return zero if no free blocks */
        if (memFreeHead == NULL) return 0;

        /* Free blocks list is sorted by logSize. Get last block to find biggest */
        MemNode* block = memFreeHead;
        for(;block->next != NULL; block = block->next);

        return (1 << block->logSize);
    }
} // end of namespace group


