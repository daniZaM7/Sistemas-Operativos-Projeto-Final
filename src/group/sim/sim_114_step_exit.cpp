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

        // Release memory used by the process
        uint32_t memAddr;
        pctGet(pid, PctMemAddr, &memAddr);
        if (memAddr != PCT_UNDEF_ADDRESS) {
            memFree(memAddr);
            uint32_t undef = PCT_UNDEF_ADDRESS;
            pctSet(pid, PctMemAddr, &undef);
        }

        // Update the job data - (finish time)
        uint32_t jid;
        pctGet(pid, PctJid, &jid);
        double t = simTime;
        jobSet(jid, JobFinishTime, &t);

        // schedule an ACTIVATE event and a DISPATCH event at current time
        feqInsert(simTime, ACTIVATE, 0);
        feqInsert(simTime, DISPATCH, 0);
    }
} // end of namespace group
