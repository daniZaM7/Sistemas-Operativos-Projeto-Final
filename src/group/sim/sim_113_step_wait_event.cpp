/*
 *  \author: 76639 - Filipe Tavares de Sousa (fsousa at ua dot pt)
 *  \author: 108467 - Marta Cristina Ferreira Coutinho de Almeida (marta.almeida03 at ua dot pt)
 *  \date: December, 2025
*/

#include "somm25nm.h"

namespace group
{
    void simStepWaitEvent(uint16_t cid)
    {
        // Get the PID of the process on this core
        uint16_t pid = simProcessorState[cid].pid;

        // Add processor to idle list
        if (simIdleHead >= simProcessorCount)
        {
            // List is empty
            simIdleHead = cid;
            simIdleTail = cid;
            simProcessorState[cid].next = simProcessorCount;
        }
        else
        {
            // Append to tail
            simProcessorState[simIdleTail].next = cid;
            simIdleTail = cid;
            simProcessorState[cid].next = simProcessorCount;
        }
        // Mark as idle
        simProcessorState[cid].idle = true;

        // Update process state to BLOCKED
        PctProcessState st = BLOCKED;
        pctSet(pid, PctState, &st);

        // Get JID associated
        uint32_t jid;
        pctGet(pid, PctJid, &jid);

        // Get duration of the next IO burst
        double ioBD;
        jobGet(jid, JobNextBurstDuration, &ioBD);

        // Advance to next burst
        uint32_t nextBI;
        jobGet(jid, JobNextBurstIndex, &nextBI);
        nextBI++;
        jobSet(jid, JobNextBurstIndex, &nextBI);

        // Schedule an EVENT_OCCURS whne I/O finishes
        feqInsert(simTime+ioBD, EVENT_OCCURS, pid);

        // Schedule DISPATCH event
        if (!rdyIsEmpty())
            feqInsert(simTime, DISPATCH, 0);
    }
} // end of namespace group

