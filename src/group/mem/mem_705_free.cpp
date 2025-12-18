/*
 *  \author 121357, José Penacho
 */

#include "mem.h"
#include "exception.h"

#include <stdio.h>
#include <stdint.h>

namespace group
{
    static MemNode* memRemoveOccupied(uint32_t addr)
    {
        /* Return early if there are no occupied blocks */
        if (memOccupiedHead == NULL)
            return NULL;

        /* Find node to remove */
        MemNode* previous = NULL;
        MemNode* current = memOccupiedHead;
        while (current && current->addr != addr)
        {
            previous = current;
            current = current->next;
        }

        /* Return NULL no block found for given address */
        if (current == NULL)
            return NULL;

        /* Remove node */
        if (previous == NULL)   /* If node is head */
            memOccupiedHead = current->next;
        else
            previous->next = current->next;

        /* Return node removed from list */
        current->next = NULL;
        return current;
    }

    static void memAddFree(MemNode* node)
    {
        node->pid = 0;
        node->next = NULL;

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
        if (node == NULL)
            throw Exception(EINVAL, __func__);

        memAddFree(node);
    }
} // end of namespace group


