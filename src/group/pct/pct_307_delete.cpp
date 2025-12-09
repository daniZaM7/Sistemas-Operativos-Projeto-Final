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
        require(pctTable != PCT_UNDEF_TABLE, "PCT module must be open");
        require(pid >= pctPidBase && pid < pctPidBase + pctPidCount, "Invalid PID");

        uint16_t index = pid - pctPidBase;
        
        if (pctTable[index] == NULL)
        {
            throw Exception(EINVAL, __func__);
        }

        // liberta a memória associada ao processo
        free(pctTable[index]);
        pctTable[index] = NULL;
    }
} // end of namespace group
