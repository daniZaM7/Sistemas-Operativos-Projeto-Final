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
    uint16_t swpRetrieve(uint32_t sizeAvailable, bool canBeBlocked)
    {
        SwpNode *current = swpHead;
        SwpNode *previous = NULL;

        // First Fit
        if (swpPolicy == FirstFit)
        {
            while (current != NULL)
            {
                // does the process fit in available memory?
                bool fits = (current->size <= sizeAvailable);
                
                // Is the state compatible?
                // If canBeBlocked is false, the process cannot be blocked.
                // If canBeBlocked is true, we accept any.
                bool stateOK = canBeBlocked ? true : (!current->blocked);

                if (fits && stateOK)
                {
                    // found
                    uint16_t pidToRemove = current->pid;

                    // remove node from list 
                    if (previous == NULL) 
                    {
                        // remove head
                        swpHead = current->next;
                        // if the list became empty, update Tail as well
                        if (swpHead == NULL)  {
                            swpTail = NULL;
                        }
                            
                    } 
                    else 
                    {
                        // remove from middle or tail
                        previous->next = current->next;
                        // if it was the last node, update Tail to the previous one
                        if (current == swpTail) swpTail = previous;
                    }

                    free(current); // Free memory
                    return pidToRemove;
                }
                // Advance
                previous = current;
                current = current->next;
            }
        }
        // First Best 
        else if (swpPolicy == FirstBest)
        {
            SwpNode *bestNode = NULL;
            SwpNode *prevBest = NULL;
            uint32_t minRemainder = 0xFFFFFFFF; // Start with the maximum possible

            // we have to traverse the whole list to find the best candidate
            while (current != NULL)
            {
                bool fits = (current->size <= sizeAvailable);
                bool stateOK = canBeBlocked ? true : (!current->blocked);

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

                // remove node from list
                if (prevBest == NULL) // if it was the head
                {
                    swpHead = bestNode->next;
                    if (swpHead == NULL) swpTail = NULL;
                }
                else // if it was middle or tail
                {
                    prevBest->next = bestNode->next;
                    if (bestNode == swpTail) swpTail = prevBest;
                }

                free(bestNode); // free memory
                return pidToRemove;
            }
        }
        // if execution reaches here, no one served
        return 0;
    }
} // end of namespace group


