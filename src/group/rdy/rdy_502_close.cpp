/*
 *  \author João Pedro Nunes Vieira
 *  \nmec 50458
 *  \data 25-11-2025
 */

#include "rdy.h"
#include "exception.h"
#include "dbc.h"

#include <stdio.h>
#include <stdint.h>

namespace group
{
    void rdyClose()
    {

        // Confirm that the POLICY is defined!
        // Teacher must have forgotten this check. Maybe unecessary bc if its open the POLICY is suposed
        // to be defined, but for the sake of behing concise, Imma put this here (just in case)
        require(rdyPolicy != RDY_UNDEF_POLICY, "ERROR: rdy_close -> rdyPolicy : Module must have a Policy set before it can be closed! ");

        // iterate the entire list untill all elements (nodes) are deleted and the queue stays empty
        while(!rdyIsEmpty()){
            RdyNode* nodeToDelete = rdyHead;
            rdyHead = rdyHead->next;
            delete nodeToDelete;
        }

        // Forcing Closure (UNDEF/NULL of queue and POlicy)
        rdyHead = RDY_UNDEF_NODE;
        rdyPolicy = RDY_UNDEF_POLICY;

    }
} // end of namespace group


