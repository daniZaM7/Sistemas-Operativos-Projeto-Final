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
    uint16_t rdyRetrieve(double curTime)
    {



        /*
        // Unecessary!!! Remove after testing stage is complete. Maintain just in case
            REASON: Already defined in the Teachers rdy.cpp file using "require"
        
        
        // BASIC CHECK: INput Argument
        if (curTime < 0.0) {
            throw Exception(EINVAL, __func__);
        }

        // CHECK: Ready must be open!
        if (rdyHead == RDY_UNDEF_NODE || rdyPolicy == RDY_UNDEF_POLICY) {
            throw Exception(EPERM, __func__);
        }
        */


        // If the list is empty, 0 must be returned;
        if (rdyIsEmpty()) {
            return 0;
        }

        // By default, take the head
        RdyNode *bestPrev = NULL;      // node before the chosen node 
        RdyNode *bestNode = rdyHead;   // chosen node

        if (rdyPolicy == HRRN) {
            // Scan list to find highest response ratio
            RdyNode *prev = NULL;
            RdyNode *curr = rdyHead;

            double bestRatio = -1.0;

            while (curr != NULL) {
                double wait = curTime - curr->queueTime;
                if (wait < 0.0) { 
                    wait = 0.0; } // Just in case something goes wrong...

                double ratio = (wait + curr->runTime) / curr->runTime;

                if (ratio > bestRatio) {
                    bestRatio = ratio;
                    bestPrev  = prev;
                    bestNode  = curr;
                }

                prev = curr;
                curr = curr->next;

            }
        }
        // else, its SPN or SRT. Int this case: 
        // bestNode = head 
        // bestPrev = NULL

        // Retrieve bestNode from list
        if (bestPrev == NULL) { 
            rdyHead = bestNode->next; // best node is at head
        } else {
            bestPrev->next = bestNode->next; 
        }

        uint16_t pid = bestNode->pid;
        free(bestNode);

        return pid;
    }

} // namespace group

        
        



