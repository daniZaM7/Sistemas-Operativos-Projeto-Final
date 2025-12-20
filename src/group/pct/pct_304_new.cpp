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
        // Search for an available PID
        uint16_t attempts = 0;
        uint16_t pid;

        while (attempts < pctPidCount)
        {
            // Circular search
            pid = pctPidBase + ((pctLastPid - pctPidBase + 1 + attempts) % pctPidCount);
            uint16_t index = pid - pctPidBase;

            // If slot is free
            if (pctTable[index] == NULL)
            {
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

        // Could not find an available PID
        throw Exception(EAGAIN, __func__);
        // return 0;
    }
} // end of namespace group
