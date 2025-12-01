/*
 *  \author Marta Almeida - 108467
 */

#include "pct.h"
#include "exception.h"
#include "dbc.h"

#include <stdio.h>
#include <stdint.h>
#include <errno.h>

namespace group
{
    void pctSet(uint16_t pid, PctField field, void *value)
    {
        require(pctTable != PCT_UNDEF_TABLE, "PCT module must be open");
        require(pid >= pctPidBase && pid < pctPidBase + pctPidCount, "Invalid PID");
        require(value != NULL, "value pointer must be valid");

        uint16_t index = pid - pctPidBase;
        
        if (pctTable[index] == NULL)
        {
            throw Exception(EINVAL, __func__);
        }

        PctNode *node = pctTable[index];

        // mete o valor do campo pedido
        switch (field)
        {
            case PctJid:
                node->jid = *((uint32_t*)value);
                break;
                
            case PctMemAddr:
                node->memAddr = *((uint32_t*)value);
                break;
                
            case PctState:
                node->state = *((PctProcessState*)value);
                break;
                
            default:
                throw Exception(EINVAL, __func__);
        }
    }
} // end of namespace group
