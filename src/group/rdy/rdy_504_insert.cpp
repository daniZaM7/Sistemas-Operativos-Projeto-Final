/*
 *  \author João Pedro Nunes Vieira
 *  \nmec 50458
 *  \data 25-11-2025
 */ 

#include "rdy.h"
#include "exception.h"

#include <stdio.h>
#include <stdint.h>
#include <cstdlib>

namespace group
{
    void rdyInsert(uint16_t pid, double curTime, double runTime)
    {
        RdyNode *insetNode = (RdyNode *)malloc(sizeof(RdyNode));
        if (insetNode == NULL)
        {
            throw Exception(errno, __func__);
        }

        // Initialize insetNode fields
        insetNode->pid = pid;
        insetNode->queueTime = curTime;
        insetNode->runTime = runTime;


        
    }
} // end of namespace group


