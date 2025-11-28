/*
 *  \author ...
 */

#include "mem.h"
#include "exception.h"

#include <stdio.h>
#include <stdint.h>

namespace group
{
    static MemNode* memRemoveOccupied(uint32_t addr)
    {
        /* Find previous of node to remove */
        MemNode* previous = NULL;
        MemNode* current = memOccupiedHead;
        while (current && current->addr != addr)
        {
            previous = current;
            current = current->next;
        }

        /* If node is head */
        if (previous == NULL)
        {
            memOccupiedHead = current->next;
        }
        else
        {
            previous->next = current->next;
        }

        return current;

    }

    static void memAddFree(MemNode* node)
    {
        node->pid = 0;

        MemNode* previous = NULL;
        MemNode* current = memFreeHead;
        while (current != NULL)
        {
            if (current->logSize > node->logSize)
                break;

            previous = current;
            current = current->next;
        }

        if (previous == NULL)
        {
            node->next = memFreeHead;
            memFreeHead = node;
        }
        else
        {
            previous->next = node;
            node->next = current;
        }
    }

    void memFree(uint32_t addr)
    {
        MemNode* node = memRemoveOccupied(addr);
        memAddFree(node);
    }
} // end of namespace group


