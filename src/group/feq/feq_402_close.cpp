/*
 *  \author Rui Albuquerque, nº 110509
 */

#include "feq.h"

#include "exception.h"

#include <stdio.h>
#include <stdint.h>
#include <cstdlib>

namespace group 
{

// ================================================================================== //

    void feqClose()
    {
        /* Free all nodes */
        FeqNode* previous = NULL;
        FeqNode* current = feqHead;
        while (current != NULL)
        {
            previous = current;
            current = current->next;
            free(previous);
        }

        /* Set queue status to closed */
        feqHead = FEQ_UNDEF_NODE;
    }

// ================================================================================== //

} // end of namespace group

