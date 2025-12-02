/*
 *  Daniel Zamurca 118799
 */

#include "swp.h"
#include "exception.h"

#include <stdio.h>
#include <stdint.h>

namespace group
{
    void swpOpen(SwpSwappingPolicy policy)
    {
        // initialize the list as null
        swpHead = NULL;
        swpTail = NULL;

        // save the policy
        swpPolicy = policy;
    }
} // end of namespace group

