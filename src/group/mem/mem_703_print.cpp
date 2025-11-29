/*
 *  \author 121357, José Penacho
 */

#include "mem.h"
#include "exception.h"

#include <cerrno>
#include <stdio.h>
#include <stdint.h>

namespace group
{
    static void memPrintHeader(FILE *fout, MemPrintMode mode, bool csv)
    {
        if (csv)
        {
            fprintf(fout, "index;address;size");
            if (mode != MemPrintFree)
                fprintf(fout, ";pid");
            fprintf(fout, "\n");

            return;
        }

        fprintf(fout, "\nMEM module internal state: ");

        switch (mode)
        {
            case MemPrintGlobal:
                fprintf(fout, "all blocks (%u):\n", memBlockCount);
                break;
            case MemPrintFree:
                fprintf(fout, "only free blocks:\n");
                break;
            case MemPrintOccupied:
                fprintf(fout, "only occupied blocks:\n");
                break;
        }
    }

    static void memPrintBlockCSV(FILE *fout, MemNode* block, MemPrintMode mode)
    {
        uint32_t blockIndex = block - memBlocks;
        uint32_t size = 1 << block->logSize;
        fprintf(fout, "%u;%#x;%#x", blockIndex, block->addr, size);

        if (mode == MemPrintFree)   /* We don't print PID on free mode */
            fprintf(fout, "\n");
        else
            fprintf(fout, ";%u\n", block->pid);
    }

    static void memPrintBlockNormal(FILE *fout, MemNode* block, MemPrintMode mode)
    {
        uint32_t blockIndex = block - memBlocks;
        uint32_t size = 1 << block->logSize;

        fprintf(fout, "  block[%u]: addr: 0x%08x; size: %#x", blockIndex,
                block->addr, size);

        if (mode == MemPrintFree)   /* if printing free block don't mention PID */
            fprintf(fout, "\n");
        else if (block->pid)
            fprintf(fout, "; PID: %u\n", block->pid);
        else
            fprintf(fout, "; PID: (none)\n");
    }

    static void memPrintBlock(FILE *fout, MemNode* block, MemPrintMode mode, bool csv)
    {
        if (csv)
            memPrintBlockCSV(fout, block, mode);
        else
            memPrintBlockNormal(fout, block, mode);

    }

    static bool memShouldPrintBlock(MemNode* block, MemPrintMode mode)
    {
        switch (mode)
        {
            case MemPrintGlobal:
                return true;
            case MemPrintFree:
                return block->pid == 0;
            case MemPrintOccupied:
                return block->pid != 0;
        }

        return false;
    }

    void memPrint(FILE *fout, MemPrintMode mode, bool csv)
    {
        if (fout == NULL)
            throw Exception(EINVAL, __func__);
        if (mode < MemPrintGlobal or mode > MemPrintOccupied)
            throw Exception(EINVAL, __func__);

        memPrintHeader(fout, mode, csv);

        for (uint32_t i = 0; i < memBlockCount; i++)
        {
            MemNode* block = &memBlocks[i];

            if (memShouldPrintBlock(block, mode))
            {
                memPrintBlock(fout, block, mode, csv);
            }
        }
    }
} // end of namespace group


