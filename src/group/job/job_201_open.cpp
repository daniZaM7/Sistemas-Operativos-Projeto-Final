/*
 *  \author: 76639 - Filipe Tavares de Sousa (fsousa at ua dot pt)
 *  
 *  \date November, 2025
 */

#include "job.h"
#include "exception.h"
#include "dbc.h"

#include <stdint.h>
#include <stdio.h>

namespace group
{

// ================================================================================== //

    void jobOpen()
    {
        /* TODO POINT: Replace next instruction with your code */
       	require(jobHead == JOB_UNDEF_NODE, "JOB module must be closed");
        jobHead = NULL;
        //throw Exception(ENOSYS, __func__);
    }

// ================================================================================== //

} // end of namespace group

