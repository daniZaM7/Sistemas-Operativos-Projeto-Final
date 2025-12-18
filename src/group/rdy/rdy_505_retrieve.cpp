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


                double run = curr->runTime;
                // If run is zero or less runTime (avoid deviding by zero)
                if (run <= 0.0) {
                    run = 1e-9; // Give run an extremly small positive value (runtime)
                }

                double ratio = (wait + run) / run;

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

            // If shortestTime of the head is negative or zero
            if (shortestTime <= 0.0){
                shortestTime = 1e-9;
            }

            while (curr != NULL) {
                double run = curr->runTime;
                if (run <= 0.0){
                    run = 1e-9;
                }

                if (run < shortestTime) {
                    shortestTime = run;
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