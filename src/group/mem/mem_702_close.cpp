/*
 *  \author 121357, José Penacho
 */

#include "mem.h"
#include "exception.h"

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

namespace group
{
    void memClose() 
    {
        /* Free all block */
        free(memBlocks);

        /* Close internal state */
        memBlocks = MEM_UNDEF_NODE;
        memBlockCount = 0;
        memMinLogSize = 0;
        memFreeHead = MEM_UNDEF_NODE;
        memOccupiedHead= MEM_UNDEF_NODE;
    }
} // end of namespace group


