/*
 *  \author 121357, José Penacho
 */

#include "mem.h"
#include "exception.h"

#include <stdio.h>
#include <stdint.h>

namespace group
{
    /* Finds a suitable free block for allocation, removes it from the free list
     * and returns it for posterior allocation */
    static MemNode* memGetFree(uint32_t size)
    {
        /* Return NULL if there are no free blocks available */
        if (memFreeHead == NULL)
            return NULL;

        /* Travel list to find first fitting block by size */
        MemNode* previous = NULL;
        MemNode* current = memFreeHead;
        while (current)
        {
            uint32_t blockSize = 1 << current->logSize;

            /* Exit on finding first block with needed size */
            if (blockSize >= size)
                break;

            previous = current;
            current = current->next;
        }

        /* No suitable block found */
        if (current == NULL)
            return NULL;

        /* Remove from free list */
        if (previous == NULL)   /* If node is head */
            memFreeHead = current->next;
        else
            previous->next = current->next;

        /* Return block to allocate */
        current->next = NULL;   /* node is currently "loose", it should not point anywhere */
        return current;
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
        /* Validate parameters */
        if (pid == 0)
            throw Exception(EINVAL, __func__);
        if (size == 0)
            throw Exception(EINVAL, __func__);

        MemNode* block = memGetFree(size);
        /* Return 0 if no block is big enough to fit the target process */
        if (block == NULL)
            return 0;

        /* Assign process and add to occupied list */
        block->pid = pid;
        memAddOccupied(block);

        /* We can get the block index by subtraction the memBlocks array address from 
         * the allocated block addres. This allows us to search the free list directly
         * instead of the full array. */
        return block - memBlocks;
    }
} // end of namespace group


