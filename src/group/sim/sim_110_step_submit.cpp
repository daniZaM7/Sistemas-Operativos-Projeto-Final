/*
 *  \author Marta Almeida 108467
 */

#include "somm25nm.h"

namespace group
{
    void simStepSubmit(uint32_t jid)
    {
        // tenta criar um novo processo na PCT
        uint16_t pid;
        try
        {
            pid = pctNew(jid);
        }

        catch (Exception &e)
        {
            // se não for possível criar o processo, marca job como finalizado
            jobSet(jid, JobFinishTime, &simTime);
            return;
        }
        
        // altera estado NEW
        PctProcessState state = NEW;
        pctSet(pid, PctState, &state);
        
        // agenda evento ADMIT para tempo atual
        feqInsert(simTime, ADMIT, pid);
    }
} // end of namespace group

