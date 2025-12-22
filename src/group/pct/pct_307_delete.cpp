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
    void pctDelete(uint16_t pid)
    {
        uint16_t index = pid - pctPidBase;

        if (pctTable[index] == NULL)
        {
            throw Exception(EINVAL, __func__);
        }

        // Free memory associated with the process
        free(pctTable[index]);
        pctTable[index] = NULL;
    }
} // end of namespace group
