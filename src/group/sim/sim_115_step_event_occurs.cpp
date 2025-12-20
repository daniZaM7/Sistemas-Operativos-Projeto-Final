/*
 *  \author João Pedro Nunes Vieira
 *  \nmec 50458
 *  \data 25-11-2025
 */

#include "somm25nm.h"

namespace group
{
    void simStepEventOccurs(uint16_t pid)
    {
        // Get current process state
        PctProcessState state;
        pctGet(pid, PctState, &state);

        // Update state to READY (from BLOCKED or S_BLOCKED)
        if (state == READY)
        {
            // continue
        }
        else if (state == BLOCKED)
        {
            state = READY;
            pctSet(pid, PctState, &state);
        }
        else if (state == S_BLOCKED)
        {
            state = S_READY;
            swpUnblock(pid);
            pctSet(pid, PctState, &state);
        }
        else
        {
            throw Exception(EPERM, __func__);
        }

        // Get job ID
        uint32_t jid;
        pctGet(pid, PctJid, &jid);

        // Get next CPU burst duration
        double burstDuration;
        jobGet(jid, JobNextBurstDuration, &burstDuration);

        // Take absolute value (last burst is negative)
        burstDuration = (burstDuration < 0) ? -burstDuration : burstDuration;

        if (state == READY)
        {
            rdyInsert(pid, simTime, burstDuration);

            // Schedule DISPATCH if there are idle processors
            if (simIdleHead < simProcessorCount)
                feqInsert(simTime, DISPATCH, 0);
        }
    }
} // end of namespace group

