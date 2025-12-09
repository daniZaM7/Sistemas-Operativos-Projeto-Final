/*
 *  \author Marta Almeida - 108467
 */

#include "pct.h"
#include "exception.h"
#include "dbc.h"

#include <stdio.h>
#include <stdint.h>

namespace group 
{
    static const char* stateToString(PctProcessState state)
    {
        switch(state)
        {
            case NEW: return "NEW";
            case RUNNING: return "RUNNING";
            case BLOCKED: return "BLOCKED";
            case READY: return "READY";
            case S_BLOCKED: return "S_BLOCKED";
            case S_READY: return "S_READY";
            case ENDED: return "ENDED";
            default: return "UNKNOWN";
        }
    }

    void pctPrint(FILE *fout, bool csv)
    {
        require(fout != NULL, "fout must be a valid file stream");
        require(pctTable != PCT_UNDEF_TABLE, "PCT module must be open");

        // modo csv 
        if (csv)
        {
            fprintf(fout, "pid;jid;memAddr;state\n");
            
            for (uint16_t i = 0; i < pctPidCount; i++)
            {
                if (pctTable[i] != NULL)
                {
                    uint16_t pid = pctPidBase + i;
                    const char *memAddrStr = (pctTable[i]->memAddr == PCT_UNDEF_ADDRESS) ? "UNDEF" : NULL;
                    
                    if (memAddrStr)
                        fprintf(fout, "%05u;%08x;%s;%s\n",
                                pid,
                                pctTable[i]->jid,
                                memAddrStr,
                                stateToString(pctTable[i]->state));
                    else
                        fprintf(fout, "%05u;%08x;0x%x;%s\n",
                                pid,
                                pctTable[i]->jid,
                                pctTable[i]->memAddr,
                                stateToString(pctTable[i]->state));
                }
            }
        }
        // modo normal
        else
        {
            // header
            fprintf(fout, "\nPCT module internal state:\n");
            
            // verifica se a tabela está vazia 
            bool isEmpty = true;
            for (uint16_t i = 0; i < pctPidCount; i++)
            {
                if (pctTable[i] != NULL)
                {
                    isEmpty = false;
                    break;
                }
            }
            
            if (isEmpty)
            {
                fprintf(fout, "  (empty)\n");
            }
            else
            {
                // printa todos os processos na ordem crescente de PID
                for (uint16_t i = 0; i < pctPidCount; i++)
                {
                    if (pctTable[i] != NULL)
                    {
                        uint16_t pid = pctPidBase + i;
                        fprintf(fout, "PID: %u\n", pid);
                        fprintf(fout, "  Job ID: 0x%08x\n", pctTable[i]->jid);
                        
                        if (pctTable[i]->memAddr == PCT_UNDEF_ADDRESS)
                            fprintf(fout, "  Memory address: UNDEF\n");
                        else
                            fprintf(fout, "  Memory address: 0x%x\n", pctTable[i]->memAddr);
                        
                        fprintf(fout, "  State: %s\n", stateToString(pctTable[i]->state));
                    }
                }
            }
        }
    }
} // end of namespace group

