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

        /*
         * Handle EVENT_OCCURS cases:
         *  -> S_BLOCKED: process was blocked and swapped out. Unblock it in SWP
         * and set to S_READY (NOTE: it is still swapped out! Cannot run immediately).
         *
         *  -> BLOCKED: process was blocked and in the memory. Set it to READY, insert into RDY
         * and schedule DISPATCH if a processor is in idle.
         *
         * ANY OTHER STATE IS INVALID FOR EVENT_OCCURS. It will raise EPERM.
         */

        PctProcessState state;
        pctGet(pid, PctState, &state);

        if (state == S_BLOCKED) {

            // Unblock swapped out blocked process in the SWP
            swpUnblock(pid);

            // Update process state to suspended ready
            PctProcessState newState = S_READY;
            pctSet(pid, PctState, &newState);

            return;
        }

        if (state == BLOCKED) {

            // Move to READY and insert into RDY
            PctProcessState newState = READY;
            pctSet(pid, PctState, &newState);

            // Get the job id (ie, jid) and the next CPU burst time
            uint32_t jid;

            pctGet(pid, PctJid, &jid);

            double burstDuration;

            jobGet(jid, JobNextBurstDuration, &burstDuration);

            // Insert into the READY queue
            rdyInsert(pid, simTime, burstDuration);

            // If there are processors that are idle, the schedule a DISPATCH
            if (simIdleHead != SIM_UNDEF_INDEX) {
                feqInsert(simTime, DISPATCH, pid);
            }

            return;
        }

        // otherwise, this event is not allowed in current state
        throw Exception(EPERM, __func__);
    }
} // end of namespace group

