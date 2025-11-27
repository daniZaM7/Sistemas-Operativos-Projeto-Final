/*
 *  \author Marta Almeida - 108467
 */

#include "pct.h"
#include "exception.h"
#include "dbc.h"

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <errno.h>

namespace group
{
    uint16_t pctNew(uint32_t jid)
    {
        require(pctTable != PCT_UNDEF_TABLE, "PCT module must be open");
        require(jid != 0, "jid must be valid");

        // procura um PID livre, começaado em lastPid + 1, de forma circular
        uint16_t attempts = 0;
        uint16_t pid;
        
        while (attempts < pctPidCount)
        {
            // calcula o próximo PID de forma circular
            pid = pctPidBase + ((pctLastPid - pctPidBase + 1 + attempts) % pctPidCount);
            uint16_t index = pid - pctPidBase;
            
            // Verifica se este slot está livre
            if (pctTable[index] == NULL)
            {
                // aloca un novo PctNode
                PctNode *newNode = (PctNode*) malloc(sizeof(PctNode));
                if (newNode == NULL)
                {
                    throw Exception(errno, __func__);
                }
                
                newNode->jid = jid;
                newNode->memAddr = PCT_UNDEF_ADDRESS;
                newNode->state = NEW;
                pctTable[index] = newNode;
                pctLastPid = pid;
                
                return pid;
            }
            
            attempts++;
        }
        
        throw Exception(EAGAIN, __func__);
    }
} // end of namespace group
