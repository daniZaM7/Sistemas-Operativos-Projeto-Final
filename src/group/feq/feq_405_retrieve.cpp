/*
 *  \author Rui Albuquerque, nº 110509
 */

#include "feq.h"

#include "exception.h"

#include <cerrno>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

namespace group 
{

// ================================================================================== //
    static FeqNode* feqRemoveFirst()
    {
        FeqNode* toReturn = feqHead;
        feqHead = feqHead->next;

        return toReturn;
    }

    bool feqRetrieve(double *time, FeqEventType *type, uint32_t *xid, bool blocking)
    {
        if (time == NULL || type == NULL || xid == NULL)
            throw Exception(EINVAL, __func__);

        /* Return false if no event to remove */
        if (feqHead == NULL)
            return false;

        /* Remove first event and pass to recipient */
        FeqNode* first = feqRemoveFirst();
        *time = first->time;
        *type = first->type;
        *xid = first->xid;

        free(first);

        return true;
    }

// ================================================================================== //

} // end of namespace group