/*
 *  \author Marta Almeida 108467
 *  \author Filipe Sousa 76639
 */

#include "somm25nm.h"

namespace group
{
    // Try to activate processes from SWP to RDY - prefer non-blocked
    void simStepActivate()
    {
        // No processes to activate
        if (swpIsEmpty())
            return;

        // Check available memory
        uint32_t sizeAvailable = memBiggestFreeBlock();
        if (sizeAvailable == 0)
            throw Exception(ENOMEM, __func__) ;

        // Get a process from SWP - first try not blocked only then blocked
        uint16_t pid = swpRetrieve(sizeAvailable, false);
        if (pid == 0)
            pid = swpRetrieve(sizeAvailable, true);

        // No process found
        if (pid == 0)
            return;

        // obtem o jid do processo
        uint32_t jid;
        pctGet(pid, PctJid, &jid);

        // obtem o tamanho de memoria necessaria
        uint32_t memSize;
        jobGet(jid, JobMemSize, &memSize);

        // Try to allocate memory for process
        uint32_t memAddr = memAlloc(pid, memSize);
        if (memAddr == 0)
        {
            throw Exception(ENOMEM, __func__);
        }

        // Memory allocation was successful
        pctSet(pid, PctMemAddr, &memAddr);
        PctProcessState state;
        pctGet(pid, PctState, &state);

        // Update process state
        if (state == S_READY)
        {

            state = READY;
            pctSet(pid, PctState, &state);

            // Insert into ready
            double burstDuration;
            jobGet(jid, JobNextBurstDuration, &burstDuration);

            // Take absolute value (last burst is negative)
            burstDuration = (burstDuration < 0) ? -burstDuration : burstDuration;

            rdyInsert(pid, simTime, burstDuration);

            // Dispatch if there is an idle processor available
            if (simIdleHead < simProcessorCount)
            {
                feqInsert(simTime, DISPATCH, 0);
            }
        }
        else if (state == S_BLOCKED)
        {
            state = BLOCKED;
            pctSet(pid, PctState, &state);
        }
    }
} // end of namespace group

