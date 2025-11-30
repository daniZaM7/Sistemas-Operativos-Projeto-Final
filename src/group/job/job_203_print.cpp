/*
 *  \author: 76639 - Filipe Tavares de Sousa (fsousa at ua dot pt)
 *  
 *  \date November, 2025
 */

#include "job.h"
#include "exception.h"

#include <stdint.h>
#include <stdio.h>

namespace group
{

// ================================================================================== //

    void jobPrint(FILE *fout, bool csv)
    {
        /* TODO POINT: Replace next instruction with your code */
        
        // Comma Separated Values format, but with semicolons as separators
        if(csv)
        {
            // Print Header
            fprintf(fout, "jid;submissionTime;finishTime;memSize;nextBurstIndex;profile\n");
            JobNode * curr_job = jobHead;
            // Print each job
            for (; curr_job != NULL; curr_job = curr_job->next)
            {
                //print JID and Submission Time
                fprintf(fout, "%08x;%.1f;", curr_job->jid, curr_job->submissionTime);

                // Print Finish Time
                // If finishTime is undefined, print "UNDEF"
                if (curr_job->finishTime == JOB_UNDEF_TIME)
                {    
                    fprintf(fout, "UNDEF;");
                }
                // Else, print finishTime
                else
                {
                    fprintf(fout, "%.1f;", curr_job->finishTime);
                }
                // Print memSize
                fprintf(fout, "0x%05x;", curr_job->memSize);
                // Print nextBurstIndex
                fprintf(fout, "%u;", curr_job->nextBurstIndex);
                // Print Profile
                int i=0;
                for (; i < JOB_MAX_BURSTS; i++)
                {
                    if(curr_job->bursts[i] == 0.0)
                    {
                        break;
                    }
                    if(i>0)
                    {
                        fprintf(fout, ",");
                    
                    }
                    fprintf(fout, "%.1f", curr_job->bursts[i]);
                }
                fprintf(fout, "\n");
            }
        }
        else
        {
            // Print Human Formatted
            
            // Print Header
            fprintf(fout, "\nJOB module internal state:\n");
            // Check if empty
            if(jobHead == NULL)
            {
                fprintf(fout, "  (empty)\n");
            }
            else 
            {
                JobNode * curr_job = jobHead;
                for (; curr_job != NULL; curr_job = curr_job->next)
                {
            // Print JID
                    fprintf(fout, "JOB: 0x%08x\n", curr_job->jid);
            // Print Submission Time
                    fprintf(fout,"  Submission time: %.1f\n", curr_job->submissionTime);
            // Print Finish Time
                    if (curr_job->finishTime == JOB_UNDEF_TIME){
                        fprintf(fout, "  Finish time: UNDEF\n");
                    }
                    else
                    {
                        fprintf(fout, "  Finish time: %.1f\n", curr_job->finishTime);
                    }
            // Print memSize
                    fprintf(fout, "  Memory size: %u/0x%05x\n", curr_job->memSize, curr_job->memSize);
            // Print nextBurstIndex
                    fprintf(fout, "  Next burst index: %u\n", curr_job->nextBurstIndex);
            // Print Profile
                    fprintf(fout, "  Burst profile: ");
                    int i=0;
                    for (; i<JOB_MAX_BURSTS; i++)
                    {
                        if(curr_job->bursts[i] == 0.0)
                        {
                            break;
                        }
                        if(i>0)
                        {
                            fprintf(fout, ", ");
                        }
                        double val = curr_job->bursts[i];
                        if(val<0)
                        {
                            val = -val;
                        }
                        fprintf(fout, "%.1f", val);
                    }
                    fprintf(fout, "\n");
                }
            }
            
        }
        //throw Exception(ENOSYS, __func__);
    }

// ================================================================================== //

} // end of namespace group

