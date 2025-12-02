/*
 *  Daniel Zamurca 118799
 */

#include "swp.h"
#include "exception.h"

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

namespace group
{
    static void swpRemove(SwpNode* previous, SwpNode* toRemove)
    {
        // remove node from list 
        if (previous == NULL) 
        {
            // remove head
            swpHead = toRemove->next;
            // if the list became empty, update Tail as well
            if (swpHead == NULL)  {
                swpTail = NULL;
            }

        } 
        else 
        {
            // remove from middle or tail
            previous->next = toRemove->next;
            // if it was the last node, update Tail to the previous one
            if (toRemove == swpTail) swpTail = previous;
        }

        free(toRemove); // Free memory
    }

    static uint16_t swpRetrieveFirstFit(uint32_t sizeAvailable, bool canBeBlocked)
    {
        SwpNode *current = swpHead;
        SwpNode *previous = NULL;

        while (current != NULL)
        {
            // Does the process fit in available memory?
            bool fits = (current->size <= sizeAvailable);

            // Is the state compatible?
            // If canBeBlocked is false, the process cannot be blocked.
            // If canBeBlocked is true, we accept any.
            bool stateOK = canBeBlocked || !current->blocked;

            if (fits && stateOK)
            {
                // found
                uint16_t pidToRemove = current->pid;
                swpRemove(previous, current);

                return pidToRemove;
            }
            // Advance
            previous = current;
            current = current->next;
        }

        return 0;
    }

    static uint16_t swpRetrieveFirstBest(uint32_t sizeAvailable, bool canBeBlocked)
    {
        SwpNode *current = swpHead;
        SwpNode *previous = NULL;
        SwpNode *bestNode = NULL;
        SwpNode *prevBest = NULL;
        uint32_t minRemainder = 0xFFFFFFFF; // Start with the maximum possible

        // we have to traverse the whole list to find the best candidate
        while (current != NULL)
        {
            bool fits = (current->size <= sizeAvailable);
            bool stateOK = canBeBlocked || !current->blocked;

            if (fits && stateOK)
            {
                uint32_t remainder = sizeAvailable - current->size;

                // If this process wastes less memory than the previous candidate
                if (remainder < minRemainder)
                {
                    minRemainder = remainder;
                    bestNode = current;
                    prevBest = previous;

                    // if the fit is perfect, that is remainder 0, we won't find better (we can only find equal)
                    if (remainder == 0) break;
                }
            }
            previous = current;
            current = current->next;
        }

        // if we found any candidate after the search
        if (bestNode != NULL)
        {
            uint16_t pidToRemove = bestNode->pid;
            swpRemove(prevBest, bestNode);

            return pidToRemove;
        }

        return 0;
    }


    uint16_t swpRetrieve(uint32_t sizeAvailable, bool canBeBlocked)
    {
        /* If list is empty return */
        if (swpHead == NULL)
            return 0;

        if (swpPolicy == FirstFit)
            return swpRetrieveFirstFit(sizeAvailable, canBeBlocked);
        else if (swpPolicy == FirstBest)
            return swpRetrieveFirstBest(sizeAvailable, canBeBlocked);

        return 0;
    }
} // end of namespace group

