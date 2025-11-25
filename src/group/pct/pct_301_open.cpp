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
        require(base > 0, "base must be greater than zero");
        require(cnt > 0, "cnt must be greater than zero");
        require(pctTable == PCT_UNDEF_TABLE, "PCT module must be closed");

        // aloca o array de ponteiros para nós da tabela de processos
        pctTable = (PctNode**) malloc(cnt * sizeof(PctNode*));
        if (pctTable == NULL)
        {
            throw Exception(errno, __func__);
        }

        // inicializa todos os ponteiros como NULL (indica portanto slots vazios)
        for (uint16_t i = 0; i < cnt; i++)
        {
            pctTable[i] = NULL;
        }

        pctPidBase = base;
        pctPidCount = cnt;
        pctLastPid = base - 1;
    }
} // end of namespace group

