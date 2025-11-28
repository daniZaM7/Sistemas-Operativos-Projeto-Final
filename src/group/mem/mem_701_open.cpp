/*
 *  \author 121357 José Penacho
 */

#include "mem.h"
#include "exception.h"

#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>

namespace group
{
    static void memInitVariables(uint32_t minLogSize, uint32_t *sizes, uint32_t cnt)
    {
        /* Count total blocks to allocate memBlock array */
        memBlockCount = 0;
        for (uint32_t i = 0; i < cnt; i++)
        {
            memBlockCount += sizes[i];
        }

        memBlocks = (MemNode*)calloc(memBlockCount, sizeof(MemNode));
        if (memBlocks == NULL)
        {
            throw (errno, __func__);
        }

        memMinLogSize = minLogSize;
        memFreeHead = NULL;
        memOccupiedHead = NULL;
    }

    void memOpen(uint32_t initAddr, uint32_t minLogSize, uint32_t *sizes, uint32_t cnt)
    {
        memInitVariables(minLogSize, sizes, cnt);

        /* Create block */
        uint32_t currentAddr = initAddr;
        uint32_t currentLogSize = minLogSize;
        uint32_t currentNumBlocks;
        uint32_t currentSize;

        uint32_t currentBlock = 0;
        MemNode* previous = memFreeHead;
        for (uint32_t i = 0; i < cnt; i++)
        {
            currentNumBlocks = sizes[i];
            currentSize = 1 << currentLogSize;
            for (uint32_t j = 0; j < currentNumBlocks; j++)
            {
                MemNode* node = &memBlocks[currentBlock];
                node->addr = currentAddr;
                node->logSize = currentLogSize;
                node->pid = 0;
                node->next = NULL;

                // Build free blocks memory list
                if (previous == NULL)
                {
                    memFreeHead = node;
                }
                else
                {
                    previous->next = node;
                }
                previous = node;

                currentAddr += currentSize;
                currentBlock++;
            }
            currentLogSize++;
        }
    }

} // end of namespace group

