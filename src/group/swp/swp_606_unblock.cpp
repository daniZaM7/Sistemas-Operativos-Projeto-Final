/*
 *  Daniel Zamurca 118799
 */

#include "swp.h"
#include "exception.h"

#include <stdio.h>
#include <stdint.h>

namespace group
{
    void swpUnblock(uint16_t pid)
    {
        SwpNode *current = swpHead;

        // traverse the list looking for the pid
        while (current != NULL)
        {
            if (current->pid == pid)
            {
                // found the process
                // change state from blocked to ready
                current->blocked = false; 
                return;
            }
            current = current->next;
        }
    }
} // end of namespace group


