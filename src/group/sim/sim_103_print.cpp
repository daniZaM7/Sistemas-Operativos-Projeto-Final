/*
 *  \author: 76639 - Filipe Tavares de Sousa (fsousa at ua dot pt)  
 *  \date: December, 2025
*/


#include "somm25nm.h"

#include <stdio.h>
#include <stdint.h>

namespace group 
{
    void simPrint(FILE *fout, uint32_t which, bool csv)
    {
        // Print SIM module
        fprintf(fout, "\nSIM module internal state:\n");

        uint32_t tmp = 0;
        for (; tmp < simProcessorCount; tmp++)
        {
            if (simProcessorState[tmp].idle)
            {
                fprintf(fout, "  proc [%u]: (idle)\n", tmp);
            }
            else
            {
                fprintf(fout, "  proc [%u]: PID %u\n", tmp, simProcessorState[tmp].pid);
            }
        }

        // Print satelitte modules
        if (which & SimPrintJob)
        {
            jobPrint(fout, csv);
        }
        if (which & SimPrintPct)
        {
            pctPrint(fout, csv);
        }
        if (which & SimPrintFeq)
        {
            feqPrint(fout, csv);
        }
        if (which & SimPrintRdy)
        {
            rdyPrint(fout, csv);
        }
        if (which & SimPrintSwp)
        {
            swpPrint(fout, csv);
        }
        if (which == SimPrintMemGlobal)
        {
            memPrint(fout, MemPrintGlobal, csv);
        }
        if (which & SimPrintMemFreeOnly)
        {
            memPrint(fout, MemPrintFree, csv);
        }
        if (which & SimPrintMemOccupiedOnly)
        {
            memPrint(fout, MemPrintOccupied, csv);
        }
    }
} // end of namespace group

