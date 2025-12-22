/*
 *  \author Marta Almeida 108467
 */

#include "somm25nm.h"
#include <stdlib.h>

namespace group
{
    void simOpen(SimParameters *param)
    {
        if (param->processorCount == 0)
            return;
        simTime = 0.0;
        simProcessorCount = param->processorCount;
        simProcessorState =
            (SimProcessorState*)malloc(simProcessorCount * sizeof(SimProcessorState));

        if (simProcessorState == NULL)
            throw Exception(ENOMEM, __func__);

        // Initialized idle processors list
        simIdleHead = 0;
        simIdleTail = simProcessorCount - 1;

        for (uint32_t i = 0; i < simProcessorCount; i++)
        {
            simProcessorState[i].idle = true;
            simProcessorState[i].next = i + 1;
        }

        // Initialize satellite modules
        jobOpen();
        pctOpen(param->basePid, param->maxPids);
        feqOpen();
        rdyOpen(param->schedulingPolicy);
        swpOpen(param->swappingPolicy);
        memOpen(param->memInitAddr,
                param->memMinLogSize,
                param->memSizes,
                param->memSizesCount);
    }
} // end of namespace group
