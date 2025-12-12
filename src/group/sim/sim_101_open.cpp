/*
 *  \author Marta Almeida 108467
 */

#include "somm25nm.h"
#include <stdlib.h>

namespace group
{
    void simOpen(SimParameters *param)
    {
        // inicializa a simulação e os módulos satélite
        simTime = 0.0;
        
        // se o parâmetro for diferente de NULL, inicializa os módulos
        if (param != NULL)
        {
            // ajusta o número de processadores
            simProcessorCount = param->processorCount;
            
            // aloca o estado dos processadores
            simProcessorState = (SimProcessorState*)malloc(simProcessorCount * sizeof(SimProcessorState));
            if (simProcessorState == NULL)
                throw Exception(ENOMEM, __func__);
            
            // inicializa o estado dos processadores
            for (uint32_t i = 0; i < simProcessorCount; i++)
            {
                simProcessorState[i].idle = true;
                simProcessorState[i].next = (i + 1 < simProcessorCount) ? i + 1 : simProcessorCount;
            }
            
            // inicializa a lista de processadores ociosos
            simIdleHead = 0;
            simIdleTail = simProcessorCount - 1;
            
            // inicializa os módulos satélite
            jobOpen();
            pctOpen(param->basePid, param->maxPids);
            feqOpen();
            rdyOpen(param->schedulingPolicy);
            swpOpen(param->swappingPolicy);
            memOpen(param->memInitAddr, param->memMinLogSize, param->memSizes, param->memSizesCount);
        }
        else
        {
            // se o parâmetro for NULL, define valores padrão
            simProcessorCount = 0;
            simProcessorState = NULL;
            simIdleHead = simProcessorCount;
            simIdleTail = simProcessorCount;
        }
    }
} // end of namespace group
