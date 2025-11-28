/*
 *  \author ...
 */

#include "mem.h"
#include "exception.h"

#include <stdio.h>
#include <stdint.h>

namespace group
{
    static void memRemoveFree(MemNode* node)
    {
        /* Find previous of node to remove */
        MemNode* previous = NULL;
        MemNode* current = memFreeHead;
        while (current && current != node)
        {
            previous = current;
            current = current->next;
        }

        /* If node is head */
        if (previous == NULL)
        {
            memFreeHead = current->next;
        }
        else
        {
            previous->next = current->next;
        }

        current->next = NULL;
    }

    static void memAddOccupied(MemNode* node)
    {
        MemNode* previous = NULL;
        MemNode* current = memOccupiedHead;
        while (current != NULL)
        {
            if (current->addr >= node->addr)
                break;

            previous = current;
            current = current->next;
        }

        if (previous == NULL)
        {
            node->next = memOccupiedHead;
            memOccupiedHead = node;
        }
        else
        {
            previous->next = node;
            node->next = current;
        }
    }

    uint32_t memAlloc(uint32_t pid, uint32_t size)
    {
        MemNode* block = NULL;
        uint32_t i = 0;
        for (i = 0; i < memBlockCount; i++)
        {
            block = &memBlocks[i];
            /* Skip occupied */
            if (block->pid) continue;

            /* Skip too small */
            uint32_t blockSize = 1 << block->logSize;
            if (blockSize < size) continue;

            /* Else pick first available block */
            break;
        }

        /* Return 0 if there is no suitable block found */
        if (i == memBlockCount) return 0;

        block->pid = pid;
        memRemoveFree(block);
        memAddOccupied(block);

        return i;
    }
} // end of namespace group


