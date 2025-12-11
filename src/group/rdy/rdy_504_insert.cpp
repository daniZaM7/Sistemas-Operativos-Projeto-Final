/*
 *  \author João Pedro Nunes Vieira
 *  \nmec 50458
 *  \data 25-11-2025
 */ 

#include "rdy.h"
#include "exception.h"

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

namespace group
{
    void rdyInsert(uint16_t pid, double curTime, double runTime)
    {
        // BASIC INSERT ARGUMENTS CHECK (its just in case...)
        if (pid == 0 || runTime < 0.0) {
            throw Exception(EINVAL, __func__);
        }


        // CHECK: Verifying if Ready is Open 
        if (rdyHead == RDY_UNDEF_NODE || rdyPolicy == RDY_UNDEF_POLICY) {
            throw Exception(EPERM, __func__);
        }

        // Allocatin the new node to insert
        RdyNode *insertNode = (RdyNode *)malloc(sizeof(RdyNode));
        if (insertNode == NULL)
        {
            throw Exception(errno, __func__);
        }


        // Initiating Inset Node Fields:
        insertNode->pid = pid;
        insertNode->queueTime = curTime;
        insertNode->runTime = runTime;
        insertNode->next = NULL; // Initializing next as NULL, just in case it ends up at the tail...somehow

        
        // NOTA: Insert is done in an ascending order of the runTime
        
        // If redyHead is missing (aka, empty) the insertNode goes to the head (first case to test)
        if (rdyHead == NULL) {
            rdyHead = insertNode;
            return;
        // If readHead is present then the insert node should go before the current head of the queue
        } else if (runTime < rdyHead->runTime) {
            insertNode->next = rdyHead;
            rdyHead = insertNode;
            return;
        } else { 
            // DO NOTHING (intentionally left BLANK)
        }

        // Find insertion point by using previous and current positions:
        RdyNode *prev = rdyHead;
        RdyNode *curr = rdyHead->next;

        // if Current position is not empty and its runTime is less or equal to the runTime
        // THEN loop and try to find the right spot to insert
        while (curr != NULL && curr->runTime <= runTime) {
            prev = curr;
            curr = curr->next;
        }

        // Insertinon:
        insertNode->next = curr;
        prev->next = insertNode;
    }

} // end of namespace group


