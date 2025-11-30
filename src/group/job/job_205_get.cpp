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
    void jobGet(uint32_t jid, JobField field, void *value)
    {
        /* replace with your code */
        
        // Find the Job
        JobNode *curr_job = jobHead;
        while(curr_job != NULL && curr_job->jid != jid)
        {
            curr_job = curr_job->next;
        }
        if(curr_job == NULL)
        {
            throw Exception(EINVAL, __func__);
        }
        // Get the requested Fields
        switch(field)
        {
            case JobSubmissionTime:
                *(double *)value = curr_job->submissionTime;
                break;
            case JobFinishTime:
                *(double *)value = curr_job->finishTime;
                break;
            case JobMemSize:
                *(uint32_t *)value = curr_job->memSize;
                break;
            case JobNextBurstIndex:
                *(uint32_t *)value = curr_job->nextBurstIndex;
                break;
            case JobNextBurstDuration:
            {
                uint32_t idx = curr_job->nextBurstIndex;
                if (idx >= JOB_MAX_BURSTS || curr_job->bursts[idx] == 0.0)
                {
                    *(double *)value = 0.0;
                }
                else
                {
                    double brst = curr_job->bursts[idx];
                    // Need to know if it is the last burst or not
                    bool is_last = false;
                    if ( (idx +1 >= JOB_MAX_BURSTS) || (curr_job->bursts[idx+1]==0.0) )
                    {
                        is_last = true;
                    } 

                    if (is_last)
                    {
                        *(double *)value = -brst;
                    }
                    else
                    {
                        *(double *)value = brst;
                    }
                    
                }
                break;
            }
            default:
                throw Exception(EINVAL, __func__);
        }
        
        //throw Exception(ENOSYS, __func__);
    }

} // end of namespace somm25nm
