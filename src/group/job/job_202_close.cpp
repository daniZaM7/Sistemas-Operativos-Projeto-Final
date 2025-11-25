/*
 *  \author 76639 Filipe Tavares de Sousa
 *  \date November, 2025
 */

#include "job.h"
#include "exception.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

namespace group
{

// ================================================================================== //

    void jobClose()
    {
        /* TODO POINT: Replace next instruction with your code */
       	require(jobHead != JOB_UNDEF_NODE, "JOB module must be open") 
        // Free all nodes in the linked list
	JobNode *curr_job = jobHead;
        while (jobHead != NULL)
        {
            JobNode *temp = curr_job->next;
            free(curr_job);
	    curr_job = next;
        }
        
        // Set module to closed state
        jobHead = JOB_UNDEF_NODE;
        
        //throw Exception(ENOSYS, __func__);
    }

// ================================================================================== //

} // end of namespace group

