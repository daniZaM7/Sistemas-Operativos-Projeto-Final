/*
 *  \author Rui Albuquerque, nº 110509
 */

#include "feq.h"

#include "exception.h"

#include <stdio.h>
#include <stdint.h>

namespace group 
{

// ================================================================================== //
    const char* FEQ_TYPE_TO_STR[] = {
        "SUBMIT",
        "ADMIT",
        "DISPATCH",
        "TIMEOUT",
        "PREEMPT",
        "WAIT_EVENT",
        "EVENT_OCCURS",
        "SUSPEND",
        "ACTIVATE",
        "EXIT",
        "DELETE"
    };

    static void feqPrintXidCSV(FILE *fout, FeqNode *event)
    {
        uint32_t xid = event->xid;

        switch (event->type)
        {
            /* Event subject is a Job */
            case SUBMIT:
                fprintf(fout, "0x%08x;---;---", xid);
                break;
            /* Event subject is a Process */
            case ADMIT:
            case EVENT_OCCURS:
            case SUSPEND:
            case DELETE:
                fprintf(fout, "---;%u;---", xid);
                break;
            /* Event subject is a Core (processor) */
            case PREEMPT:
            case WAIT_EVENT:
            case EXIT:
            case TIMEOUT:
                fprintf(fout, "---;---;%u", xid);
                break;
            default:
                fprintf(fout, "---;---;---");
        }
    }

    static void feqPrintXidNormal(FILE *fout, FeqNode *event)
    {
        uint32_t xid = event->xid;

        switch (event->type)
        {
            /* Event subject is a Job */
            case SUBMIT:
                fprintf(fout, "  JID: 0x%08x\n", xid);
                break;
            /* Event subject is a Process */
            case ADMIT:
            case EVENT_OCCURS:
            case SUSPEND:
            case DELETE:
                fprintf(fout, "  PID: %u\n", xid);
                break;
            /* Event subject is a Core (processor) */
            case PREEMPT:
            case WAIT_EVENT:
            case EXIT:
            case TIMEOUT:
                fprintf(fout, "  CID: %u\n", xid);
                break;
            default:
                break;
        }
    }

    static void feqPrintHeader(FILE *fout, bool csv)
    {
        if (csv)
            fprintf(fout, "time;event;jid;pid;cid\n");
        else
            fprintf(fout, "\nFEQ module internal state:\n");

    }

    static void feqPrintNodeCSV(FILE *fout, FeqNode *event)
    {
        fprintf(fout, "%.1f;", event->time);
        fprintf(fout, "%s;", FEQ_TYPE_TO_STR[event->type]);
        feqPrintXidCSV(fout, event);
        fprintf(fout, "\n");
    }

    static void feqPrintNodeNormal(FILE *fout, FeqNode *event)
    {
        fprintf(fout, "Time: %.1f\n", event->time);
        fprintf(fout, "  type: %s\n", FEQ_TYPE_TO_STR[event->type]);
        feqPrintXidNormal(fout, event);
    }

    void feqPrint(FILE *fout, bool csv)
    {
        if (fout == NULL)
            throw Exception(EINVAL, __func__);

        feqPrintHeader(fout, csv);

        /* If list is empty */
        if (feqHead == NULL)
        {
            if (!csv)
                fprintf(fout, "  (empty)\n");
            return;
        }

        /* Print all nodes */
        for (FeqNode* event = feqHead; event != NULL; event = event->next)
        {
            if (csv)
                feqPrintNodeCSV(fout, event);
            else
                feqPrintNodeNormal(fout, event);
        }
    }

// ================================================================================== //

} // end of namespace group
