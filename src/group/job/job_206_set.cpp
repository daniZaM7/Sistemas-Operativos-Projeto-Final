/*
 *  \author: 76639 - Filipe Tavares de Sousa (fsousa at ua dot pt)
    *
*   \date November, 2025
 */

#include "job.h"
#include "exception.h"

#include <stdint.h>
#include <stdio.h>

namespace group
{
    void jobSet(uint32_t jid, JobField field, void *value)
    {
        /* replace with your code */
        // Find the Job
        JobNode *curr_job = jobHead;
        while(curr_job != NULL && curr_job->jid != jid)
        {
            curr_job = curr_job->next;
        }
        if (curr_job == NULL)
        {
            throw Exception(EINVAL, __func__);
        }
        // Set the requested Fields
        switch(field){
            case JobFinishTime:
                curr_job->finishTime = *(double *)value;
                break;
            case JobNextBurstIndex:
                curr_job->nextBurstIndex = *(uint32_t *)value;
                break;
            // Next three fields not directly settable
            case JobSubmissionTime:
            case JobMemSize:
            case JobNextBurstDuration:
                throw Exception(EACCES, __func__);
            default:
                throw Exception(EINVAL, __func__);
        }        
        
        
        //throw Exception(ENOSYS, __func__);
    }

} // end of namespace somm25nm
