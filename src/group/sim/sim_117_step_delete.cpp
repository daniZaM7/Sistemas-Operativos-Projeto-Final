/*
 *  \author: 76639 - Filipe Tavares de Sousa (fsousa at ua dot pt)
 *  \author: 108467 - Marta Cristina Ferreira Coutinho de Almeida (marta.almeida03 at ua dot pt)
 *  \date: December, 2025
*/

#include "somm25nm.h"

namespace group
{
    void simStepDelete(uint16_t pid)
    {
        // Update the job data - (finish time)
        uint32_t jid;
        pctGet(pid, PctJid, &jid);
        double t = simTime;
        jobSet(jid, JobFinishTime, &t);

        // Free process memory
        uint32_t memAddr;
        pctGet(pid, PctMemAddr, &memAddr);
        if (memAddr != PCT_UNDEF_ADDRESS) {
            memFree(memAddr);
        }

        // Delete process from PCT
         pctDelete(pid);
 
         // Activate a suspended process if possible
         if (!swpIsEmpty())
             feqInsert(simTime, ACTIVATE, 0);
    }
} // end of namespace group

