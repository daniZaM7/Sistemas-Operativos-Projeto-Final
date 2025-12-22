/*
 *  \author Marta Almeida - 108467
 */

#include "pct.h"
#include "exception.h"
#include "dbc.h"

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

namespace group 
{
    void pctOpen(uint16_t base, uint16_t cnt)
    {
        // Allocate the array of pointers
        pctTable = (PctNode**) malloc(cnt * sizeof(PctNode*));
        if (pctTable == NULL)
        {
            throw Exception(errno, __func__);
        }

        // Initialize all to NULL (empty slots)
        for (uint16_t i = 0; i < cnt; i++)
        {
            pctTable[i] = NULL;
        }

        pctPidBase = base;
        pctPidCount = cnt;
        pctLastPid = base - 1;
    }
} // end of namespace group
