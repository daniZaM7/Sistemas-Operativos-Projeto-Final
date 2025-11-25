/*
 *  \author: 76639 - Filipe Tavares de Sousa (fsousa at ua dot pt) 

 *  \date November, 2025
 */

#include "job.h"
#include "exception.h"
#include "dbc.h"


#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

namespace group
{

// ================================================================================== //

    void jobClose()
    {
        require(jobHead != JOB_UNDEF_NODE, "JOB module must be open");
        
        // Free all nodes in the queue
        JobNode *current = jobHead;
        while (current != NULL)
        {
            JobNode *next = current->next;
            free(current);
            current = next;
        }
        
        // Set to closed state
        jobHead = JOB_UNDEF_NODE;
    }

// ================================================================================== //

} // end of namespace group