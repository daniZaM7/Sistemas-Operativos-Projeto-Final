/*
 *  \author Marta Almeida 108467
 */

#include "somm25nm.h"

namespace group
{
    void simStepSubmit(uint32_t jid)
    {
        uint16_t pid = pctNew(jid);
        // No process available
        if (pid == 0)
        {
            jobSet(jid, JobFinishTime, &simTime);
            return;
        }

        // Process created, set state and schedule admission
        PctProcessState state = NEW;
        pctSet(pid, PctState, &state);

        feqInsert(simTime, ADMIT, pid);
    }
} // end of namespace group

