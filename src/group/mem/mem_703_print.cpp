/*
 *  \author 121357 José Penacho
 */

#include "mem.h"
#include "exception.h"

#include <stdio.h>
#include <stdint.h>

namespace group
{
    static void memPrintAllBlocks(FILE *fout, bool csv)
    {
        /* Print header */
        if (csv)
            fprintf(fout, "index;address;size;pid\n");
        else
            fprintf(fout, "\nMEM module internal state: all blocks (%u):\n", memBlockCount);

        /* Print nodes */
        for (uint32_t i = 0; i < memBlockCount; i++)
        {
            MemNode b = memBlocks[i];
            uint32_t size = 1 << b.logSize;

            if (csv)
            {
                uint32_t size = 1 << b.logSize;
                fprintf(fout, "%u;%#x;%#x;%u\n", i, b.addr, size, b.pid);
            }
            else
            {
                fprintf(fout, "  block[%u]: addr: 0x%08x; size: %#x; PID: ", i, b.addr, size);

                if (b.pid)
                    fprintf(fout, "%u\n", b.pid);
                else
                    fprintf(fout, "(none)\n");
            }
        }
    }

    static void memPrintFreeBlocks(FILE *fout, bool csv)
    {
        /* Print header */
        if (csv)
            fprintf(fout, "index;address;size\n");
        else
            fprintf(fout, "\nMEM module internal state: only free blocks:\n");

        /* Print nodes */
        for (uint32_t i = 0; i < memBlockCount; i++)
        {
            MemNode b = memBlocks[i];
            uint32_t size = 1 << b.logSize;

            if (b.pid) continue;

            if (csv)
            {
                uint32_t size = 1 << b.logSize;
                fprintf(fout, "%u;%#x;%#x\n", i, b.addr, size);
            }
            else
            {
                fprintf(fout, "  block[%u]: addr: 0x%08x; size: %#x\n", i, b.addr, size);
            }
        }
    }

    static void memPrintOccupiedBlocks(FILE *fout, bool csv)
    {
        /* Print header */
        if (csv)
            fprintf(fout, "index;address;size;pid\n");
        else
            fprintf(fout, "\nMEM module internal state: only occupied blocks:\n");

        /* Print nodes */
        for (uint32_t i = 0; i < memBlockCount; i++)
        {
            MemNode b = memBlocks[i];
            uint32_t size = 1 << b.logSize;

            if (!b.pid) continue;

            if (csv)
            {
                uint32_t size = 1 << b.logSize;
                fprintf(fout, "%u;%#x;%#x;%u\n", i, b.addr, size, b.pid);
            }
            else
            {
                fprintf(fout, "  block[%u]: addr: 0x%08x; size: %#x; PID: %u\n", i, b.addr,
                        size, b.pid);
            }
        }
    }

    void memPrint(FILE *fout, MemPrintMode mode, bool csv)
    {
        switch (mode)
        {
            case MemPrintGlobal:
                memPrintAllBlocks(fout, csv);
                break;
            case MemPrintFree:
                memPrintFreeBlocks(fout, csv);
                break;
            case MemPrintOccupied:
                memPrintOccupiedBlocks(fout, csv);
                break;
        }

    }
} // end of namespace group


