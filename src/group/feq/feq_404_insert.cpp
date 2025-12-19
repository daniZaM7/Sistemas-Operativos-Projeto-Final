/*
 *  \author Rui Albuquerque, nº 110509
 */

#include "feq.h"

#include "exception.h"

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

namespace group 
{

// ================================================================================== //
    static FeqNode* feqEventCreate(double time, FeqEventType type, uint32_t xid)
    {
        FeqNode* node = (FeqNode*)calloc(1, sizeof(FeqNode));
        if (node == NULL)
            return NULL;

        node->time = time;
        node->type = type;
        node->xid = xid;
        node->next = NULL;

        return node;
    }

    /* Priority for types WAIT_EVENT, EXIT, TIMEOUT and PREEMPT */
    static bool feqEventIsHighPrio(FeqNode* event)
    {
        return (event->type == WAIT_EVENT ||
                event->type == EXIT ||
                event->type == TIMEOUT ||
                event->type == PREEMPT);

    }

    static bool feqEventComesFirst(FeqNode* a, FeqNode* b)
    {
        /* Regular case: order by ascending time */
        if (a->time != b->time)
            return a->time < b->time;

        /* If tied in time, dispatches should come first */
        if (a->time == b->time &&
            a->type == DISPATCH &&
            b->type != DISPATCH)
        {
                return true;
        }

        /* If a is prioritary and b is not, a comes first */
        if (feqEventIsHighPrio(a) && !feqEventIsHighPrio(b))
            return true;

        return false;
    }

    void feqInsert(double time, FeqEventType type, uint32_t xid)
    {
        if (time < 0 || xid == 0)
            throw Exception(EINVAL, __func__);
        if (type < SUBMIT || type > DELETE)
            throw Exception(EINVAL, __func__);

        /* Create node to insert */
        FeqNode* toInsert = feqEventCreate(time, type, xid);
        if (toInsert == NULL)
            throw Exception(errno, __func__);

        /* Travel list to find insertion spot */
        FeqNode* previous = NULL;
        FeqNode* current = feqHead;
        while (current != NULL)
        {
            if (feqEventComesFirst(toInsert, current))
                break;

            previous = current;
            current = current->next;
        }

        /* Insert in list */
        if (previous == NULL)   /* Insert at head */
        {
            toInsert->next = feqHead;
            feqHead = toInsert;
        }
        else
        {
            previous->next = toInsert;
            toInsert->next = current;
        }
    }

// ================================================================================== //

} // end of namespace group
