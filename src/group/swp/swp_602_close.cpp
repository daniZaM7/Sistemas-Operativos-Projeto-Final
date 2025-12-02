/*
 *  Daniel Zamurca 118799
 */

#include "swp.h"
#include "exception.h"

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

namespace group
{
    void swpClose()
    {
        // free all memory
        SwpNode* current = swpHead;
        while (current != nullptr) {
            SwpNode* nextNode = current->next;
            free(current);
            current = nextNode;
        }
        // reset variables to undef state
        swpHead = SWP_UNDEF_NODE;
        swpTail = SWP_UNDEF_NODE;
        swpPolicy = SWP_UNDEF_POLICY;
    }
} // end of namespace group

