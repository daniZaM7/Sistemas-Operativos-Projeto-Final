/*
 *  \author Daniel Zamurca 118799
 */

#include "somm25nm.h"

namespace group
{
    void simStepAdmit(uint16_t pid)
    {
        // get the Job ID associated with this process
        uint32_t jid;
        pctGet(pid, PctJid, &jid);

        // get the memory size required by the job
        uint32_t memSize;
        jobGet(jid, JobMemSize, &memSize);

        // try to allocate memory for the process
        uint32_t memAddr = memAlloc(pid, memSize);

        if (memAddr != 0) {
            // case A: Memory Allocation Successful
            // the process goes to main memory (READY state)

            // set the memory address
            pctSet(pid, PctMemAddr, &memAddr);

            // set state to ready
            PctProcessState state = READY;
            pctSet(pid, PctState, &state);

            // get the duration of the next burst (CPU burst) from the Job
            double burstDuration;
            jobGet(jid, JobNextBurstDuration, &burstDuration);
            // If negative burst is last, either way rdyInsert cannot receive a negative value
            // so take the absolute
            burstDuration = (burstDuration < 0) ? -burstDuration : burstDuration;
            rdyInsert(pid, simTime, burstDuration);

            // if there are idle processors, we must schedule a dispatch to run this process immediately
            if (simIdleHead != SIM_UNDEF_INDEX) {
                // schedule a dispatch event at the current time
                // the pid is passed as the event ID, though the scheduler will pick from RDY
                feqInsert(simTime, DISPATCH, pid);
            }
        } else {
            // case B: memory allocation failed
            // the process goes to swap (SUSPENDED_READY state)

            // set state to SUSPENDED_READY (S_READY)
            PctProcessState state = S_READY;
            pctSet(pid, PctState, &state);

            // insert into swap queue (SWP)
            // 'blocked' is false because the process is ready to run, just waiting for memory
            swpInsert(pid, memSize, false);
        }
    }
} // end of namespace group

