/*
 *  \author Daniel Zamurca 118799
 */

#include "somm25nm.h"

namespace group 
{
    void simClose(bool closeSatelliteModules) 
    {
        // close satellite modules
        if (closeSatelliteModules)
        {
            jobClose();
            pctClose();
            feqClose();
            rdyClose();
            swpClose();
            memClose();
        }

        // free memory allocated for processor state
        if (simProcessorState != SIM_UNDEF_POINTER) {
            free(simProcessorState);
        }

        // reset variables
        simTime = SIM_UNDEF_TIME;
        simProcessorCount = 0;
        simProcessorState = SIM_UNDEF_POINTER;
        simIdleHead = SIM_UNDEF_INDEX;
        simIdleTail = SIM_UNDEF_INDEX;
    }
} // end of namespace group

