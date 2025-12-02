/*
 *  Daniel Zamurca 118799
 */

#include "swp.h"
#include "exception.h"

#include <stdio.h>
#include <stdint.h>

namespace group
{
    void swpPrint(FILE *fout, bool csv)
    {
        SwpNode *current = swpHead;

        if (csv)
        {
            fprintf(fout, "pid;size;blocked\n");
            
            while (current != NULL)
            {
                // print values separated by semicolons
                fprintf(fout, "%hu;%u;%s\n", 
                        current->pid, 
                        current->size, 
                        current->blocked ? "true" : "false");
                
                current = current->next;
            }
        }
        else
        {
            // NORMAL MODE
            fprintf(fout, "SWP queue internal state:\n");

            if (current == NULL)
            {
                // If the list is empty
                fprintf(fout, "  (empty)\n");
            }
            else
            {
                while (current != NULL)
                {
                    // Determines the state string based on the 'blocked' boolean
                    const char *stateStr = current->blocked ? "SUSPENDED_BLOCKED" : "SUSPENDED_READY";

                    fprintf(fout, "  PID: %hu;   size: %u/%#x;   state: %s\n", 
                            current->pid, 
                            current->size, current->size, // Print size in decimal and hex
                            stateStr);
                    
                    current = current->next;
                }
            }
        }
    }
} // end of namespace group


