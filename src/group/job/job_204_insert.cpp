/*
 *  \author: 76639 - Filipe Tavares de Sousa (fsousa at ua dot pt)
    *
    * \date November, 2025
 */

#include "job.h"
#include "exception.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

namespace group
{

// ================================================================================== //
    /* Helper functions prototypes */
    static JobNode* createJobNode(uint32_t, double, uint32_t, double*);

    void jobInsert(uint32_t jid, double submissionTime, uint32_t memSize, double *burstProfile)
    {
        /* TODO POINT: Replace next instruction with your code */
        JobNode *newNode = (JobNode *)malloc(sizeof(JobNode));
        if (newNode == NULL)
        {
            throw Exception(errno, __func__);
        }
        // Initialize newNode fields
        newNode->jid = jid;
        newNode->submissionTime = submissionTime;
        newNode->finishTime = JOB_UNDEF_TIME;
        newNode->memSize = memSize;
        newNode->nextBurstIndex = 0;
        // Copy burst profile to newNode
        for(int i = 0; i < JOB_MAX_BURSTS; i++)
        {
            newNode->bursts[i] = burstProfile[i];
        }

        // Insert in sorted order based on jid
        if (jobHead == NULL || jobHead->jid > jid)
        {
        // Insert at head
            newNode->next = jobHead;
            jobHead = newNode;
        }
        else
        {
        // Find insertion point
            JobNode *curr_node = jobHead;
            while(curr_node->next != NULL && curr_node->next->jid < jid)
            {
                curr_node = curr_node->next;
            }
        // Check for duplicate jid
            if(curr_node->jid == jid || (curr_node->next != NULL && curr_node->next->jid == jid))
            {
                free(newNode);
                throw Exception(EINVAL, __func__);
            }

        // Insert newNode
            newNode->next = curr_node->next;
            curr_node->next = newNode;
        }
        
        //throw Exception(ENOSYS, __func__);
    }

// ================================================================================== //

} // end of namespace group

