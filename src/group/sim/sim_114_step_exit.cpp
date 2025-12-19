/*
 *  \author João Pedro Nunes Vieira
 *  \nmec 50458
 *  \data 25-11-2025
 */

#include "somm25nm.h"

namespace group
{
    void simStepExit(uint16_t cid) {

        // Get the PID of the process running on the CPU
        uint16_t pid = simProcessorState[cid].pid;

        // Adding processor to the sim idle list
        if (simIdleHead == SIM_UNDEF_INDEX) {

            // list empty
            simIdleHead = cid;
            simIdleTail = cid;
            simProcessorState[cid].idle = true;
            simProcessorState[cid].next = simProcessorCount;

        } else {

            // append to tail
            simProcessorState[simIdleTail].next = cid;
            simProcessorState[cid].next = simProcessorCount;
            simIdleTail = cid;
            simProcessorState[cid].idle = true;

        }

        // Updating the process state to "ENDED"
        PctProcessState st = ENDED;
        pctSet(pid, PctState, &st);

        // Pick next event
        uint32_t pid_to_insert = rdyRetrieve(simTime);
        if (pid_to_insert)
        {
            // feqInsert(simTime, ACTIVATE, pid_to_insert);
            feqInsert(simTime, DISPATCH, cid);
        }
        else
        {
            feqInsert(simTime, DELETE, pid);
        }

    }
} // end of namespace group
