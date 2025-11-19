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
    void pctClose()
    {
        require(pctTable != PCT_UNDEF_TABLE, "PCT module must be open");

        // liberta todas as entradas de PctNode alocadas
        for (uint16_t i = 0; i < pctPidCount; i++)
        {
            if (pctTable[i] != NULL)
            {
                free(pctTable[i]);
                pctTable[i] = NULL;
            }
        }

        free(pctTable);

        pctTable = PCT_UNDEF_TABLE;
        pctPidBase = 0;
        pctPidCount = 0;
        pctLastPid = 0;
    }
} // end of namespace group

