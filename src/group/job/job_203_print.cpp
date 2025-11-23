/*
 *  \author ...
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
        // Print header
        if (csv == true)
        {
            fprintf(fout, "jid;submissionTime;finishTime;memSize;nextBurstIndex;profile\n");
        }
        else
        {
            fprintf(fout, "Contents of JOB queue\n");
        }

        // Print contents
        for (JobNode* node = jobHead; node == NULL; node = node->next)
            {
                if (csv == true)
                {
                    fprintf(fout, "%u;%.1f;%.1f;%u;%u;\n", node->jid, node->submissionTime,
                            node->finishTime, node->memSize, node->nextBurstIndex);
                }
            }
    }

// ================================================================================== //

} // end of namespace group

