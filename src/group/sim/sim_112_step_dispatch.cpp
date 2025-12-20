/*
 *  \author João Pedro Nunes Vieira
 *  \nmec 50458
 *  \data 25-11-2025
 */

#include "somm25nm.h"

namespace group
{
    void simStepDispatch()
    {
        // Return if no idle processors available
        if (simIdleHead >= simProcessorCount)
            return;

        uint16_t pid = rdyRetrieve(simTime);
        // Return is there is no process
        if (!pid)
            return;

        // Get the older idle process from the list
        uint16_t cid = simIdleHead;

        // Update idle list: Remove this processor from the idle list
        if (simIdleHead == simIdleTail)
        {
            // This was the only idle processor:
            simIdleHead = simProcessorCount;
            simIdleTail = simProcessorCount;
        }
        else
        {
            // Move the head to the next idle processor
            simIdleHead = simProcessorState[simIdleHead].next;
        }

        // Update processor state: Mark as busy and assign the process
        simProcessorState[cid].idle = false;
        simProcessorState[cid].pid = pid;

        // Update process state to "RUNNING"
        PctProcessState state = RUNNING;
        pctSet(pid, PctState, &state);

        // Get the job ID associated with the process
        uint32_t jid;
        pctGet(pid, PctJid, &jid);

        // Get the duration of the next CPU burst and advance in the index
        double burstDuration;
        jobGet(jid, JobNextBurstDuration, &burstDuration);

        // Advance to next burst
        uint32_t nextBurstIndex;
        jobGet(jid, JobNextBurstIndex, &nextBurstIndex);
        nextBurstIndex++;
        jobSet(jid, JobNextBurstIndex, &nextBurstIndex);

        // Check if this is the last CPU burst (negative value if tis true)
        if (burstDuration < 0)
        {
            // Last CPU burst - schedule the EXIT event
            feqInsert(simTime + (-burstDuration), EXIT, cid);
        }
        else
        {
            // Not the last burst - schedule for a  WAIT_EVENT
            feqInsert(simTime + burstDuration, WAIT_EVENT, cid);
        }
    }
} // end of namespace group
