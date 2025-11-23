/*
 *  \author ...
 */

#include "job.h"
#include "exception.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

namespace group
{

// ================================================================================== //
    /* Helper functions prototypes */
    static JobNode* createJobNode(uint32_t, double, uint32_t, double*);

    void jobInsert(uint32_t jid, double submissionTime, uint32_t memSize, double *burstProfile)
    {
        /* Allocate new node to insert */
        struct JobNode* toInsert = createJobNode(jid, submissionTime, memSize, burstProfile);

        /* Find ordered position to insert */
        struct JobNode *previous, *current;
        for (previous = NULL, current = jobHead; current != NULL;
             previous = current, current = current->next)
        {
            /* Queue must be sorted by ascending jid order.
             * If node to insert jid is less than the next we found the insertion spot
             * If jid of node to insert already exists throw error, do not allow duplicates
             */
            if (toInsert->jid < current->jid) break;
            if (toInsert->jid == current->jid) throw Exception(EINVAL, __func__);
        }

        if (previous != NULL)
        {
            previous->next = toInsert;
        }
        else /* Insert at the beginning of the list */
        {
            jobHead = toInsert;
        }

        toInsert->next = current;
    }

    /* Helpers */
    static JobNode* createJobNode(uint32_t jid, double submissionTime, uint32_t memSize, double *burstProfile)
    {
        struct JobNode* newNode = (struct JobNode*)calloc(1, sizeof(struct JobNode));
        if (newNode == NULL) throw Exception(errno, __func__);

        /* Validate parameters */
        if (memSize == 0) throw Exception(EINVAL, __func__); // TODO: might not be needed
        if (burstProfile == NULL) throw Exception(EINVAL, __func__);

        newNode->jid = jid;
        newNode->submissionTime = submissionTime;
        newNode->finishTime = JOB_UNDEF_TIME;      // No finish time
        newNode->memSize = memSize;
        newNode->nextBurstIndex = 0;
        memcpy(newNode->bursts, burstProfile, JOB_MAX_BURSTS * sizeof(double));
        newNode->next = NULL;

        return newNode;

    }

// ================================================================================== //

} // end of namespace group

