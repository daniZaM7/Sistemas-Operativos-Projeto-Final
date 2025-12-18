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
        } else if (rdyPolicy == SRT) {

            RdyNode *prev = NULL;
            RdyNode *curr = rdyHead;
            double shortestTime = bestNode->runTime;

            while (curr != NULL) {
                if(curr->runTime < shortestTime){
                    shortestTime = curr->runTime;
                    bestPrev = prev;
                    bestNode = curr;
                }
                prev = curr;
                curr = curr->next;
            }
        }

        // else, its SPN and in this case, takes the Head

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