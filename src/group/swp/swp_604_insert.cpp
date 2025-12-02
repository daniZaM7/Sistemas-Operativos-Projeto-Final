/*
 *  Daniel Zamurca 118799
 */

#include "swp.h"
#include "exception.h"

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

namespace group
{
    void swpInsert(uint16_t pid, uint32_t size, bool blocked)
    {
        // allocate memory with malloc
        SwpNode *newNode = (SwpNode*) malloc(sizeof(SwpNode));
        if (newNode == NULL) {
            throw Exception (errno, __func__);
        }

        newNode->pid = pid;
        newNode->size = size;
        newNode->blocked = blocked;
        newNode->next = NULL; // as it stays at the end, there is no one following

        // insert at the Tail
        if (swpHead == NULL)
        {
            // if the list was empty
            swpHead = newNode;
        }
        else
        {
            // if elements already exist
            swpTail->next = newNode;
            
            // the new one becomes the last
        }
        swpTail = newNode;
    }
} // end of namespace group


