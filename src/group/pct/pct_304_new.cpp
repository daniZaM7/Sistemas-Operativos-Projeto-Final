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

        // Following is a linear search producing results similar to those observed
        // in the binary implementation
        uint16_t pid;

        for (uint16_t i = 0; i < pctPidCount; i++)
        {
            pid = pctPidBase + i;
            // If slot is free
            if (pctTable[i] == NULL)
            {
                PctNode *newNode = (PctNode*) malloc(sizeof(PctNode));
                if (newNode == NULL)
                {
                    throw Exception(errno, __func__);
                }

                newNode->jid = jid;
                newNode->memAddr = PCT_UNDEF_ADDRESS;
                newNode->state = NEW;
                pctTable[i] = newNode;
                pctLastPid = pid;

                return pid;
            }
        }
        // Following is a circular search in line with the behavior described in the
        // documentation. It has been commented out due to not conforming with the expected
        // output

        // uint16_t attempts = 0;
        // while (attempts < pctPidCount)
        // {
        //     // Circular search
        //     pid = pctPidBase + ((pctLastPid - pctPidBase + 1 + attempts) % pctPidCount);
        //     uint16_t index = pid - pctPidBase;
        //
        //     // If slot is free
        //     if (pctTable[index] == NULL)
        //     {
        //         PctNode *newNode = (PctNode*) malloc(sizeof(PctNode));
        //         if (newNode == NULL)
        //         {
        //             throw Exception(errno, __func__);
        //         }
        //
        //         newNode->jid = jid;
        //         newNode->memAddr = PCT_UNDEF_ADDRESS;
        //         newNode->state = NEW;
        //         pctTable[index] = newNode;
        //         pctLastPid = pid;
        //
        //         return pid;
        //     }
        //
        //     attempts++;
        // }

        // Could not find an available PID
        throw Exception(EAGAIN, __func__);
        // return 0;
    }
} // end of namespace group
