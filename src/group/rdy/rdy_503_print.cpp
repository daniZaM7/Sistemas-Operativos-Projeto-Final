/*
 *  \author João Pedro Nunes Vieira
 *  \nmec 50458
 *  \data 25-11-2025
 */ 

#include "rdy.h"
#include "exception.h"

#include <stdio.h>
#include <stdint.h>
#include <assert.h>


namespace group {
    static void rdyPrintCSV(FILE *fout);    // CSV MODE
    static void rdyPrintHuman(FILE *fout);  // NORMAL MODE

    // ####################################################
    // READY PRINT :
    // #############
        
    void rdyPrint(FILE *fout, bool csv) {
        if(csv) {
            rdyPrintCSV(fout);
        } else {
            rdyPrintHuman(fout);
        }    
    }        

    static void rdyPrintCSV(FILE *fout){
        fprintf(fout, "pid;queueTime;runTime\n");
        RdyNode * currProcess = rdyHead;
        
        for (; currProcess != NULL ; currProcess = currProcess->next){
            // print PID - PID of a process (Units: uint16_t)
            fprintf(fout, "%d;", currProcess->pid);

            // print QueueTime - Time at which the process was inserted into the RDY queue (Units: double - 1 decimal space)
            fprintf(fout, "%.1f;", currProcess->queueTime );

            // print runTime - Estimated time of the next process CPU burst (Units: double - 1 decimal space)
            fprintf(fout, "%.1f", currProcess->runTime);

            // New Line:
            fprintf(fout, "\n");
        }
    }
    
    static void rdyPrintHuman(FILE *fout){
        // Check if Queue is Empty
        fprintf(fout, "\nRDY module internal state:\n");
        if(rdyHead == NULL) {
            fprintf(fout, "  (empty)\n");
        } else {
            RdyNode * currProcess = rdyHead;
            for (; currProcess != NULL; currProcess = currProcess->next) {
                // Print PID:
                fprintf(fout, "  PID: %d;", currProcess->pid);
                
                // Print Queue Time:
                fprintf(fout, "   queue time: %.1f;", currProcess->queueTime);
                
                // Print Burst Time:
                fprintf(fout, "   burst time: %.1f", currProcess->runTime);
                
                // New Line:
                fprintf(fout, "\n");
            }
        }
    }
} // end of namespace group


