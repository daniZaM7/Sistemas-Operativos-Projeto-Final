/*
 *  
 *  Rui Albuquerque, nº 110509
 *
 *  \author
 */

#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <libgen.h>
#include <termios.h>

#include <string>
#include <iostream>
#include <map>

#include "somm25nm.h"


/* ******************************************** */
/* print help message */
static void printUsage(const char *cmd_name)
{
    printf("Sinopsis: %s [OPTIONS]\n"
           "  OPTIONS:\n"
           "  -i infile      --- set input file (default: stdin)\n"
           "  -o outfile     --- set log file (default: stdout)\n"
           "  -O outfile     --- set probbing file (default: stdout)\n"
           "  -P num-num     --- set probe ID range (default: 0-0)\n"
           "  -A num-num     --- add range of IDs to probe configuration\n"
           "  -R num-num     --- remove range of IDs from probe configuration\n"
           "  -b             --- set bin selection map to 100-799\n"
           "  -g             --- set bin selection map to 0-0 (default)\n"
           "  -a num-num     --- add range of IDs to bin selection map\n"
           "  -r num-num     --- remove range of IDs from bin selection map\n"
           "  -n             --- run without pause (default: pause)\n"
           "  -h             --- print this help\n", cmd_name);
}

bool noPause()
{
   return true;
}

bool termPause()
{
    static bool firstTime = true;
    static struct termios prev, cur;
    if (firstTime)
    {
        firstTime = false;
        tcgetattr(STDIN_FILENO, &prev);
        cur = prev;
        cur.c_lflag &= (~ICANON);
        tcsetattr(STDIN_FILENO, TCSANOW, &cur);
    }

    printf("Continue (Y/n)? "); fflush(stdout);
    while (true)
    {
        int res = getchar();
        if (res == '\n') break;
        printf("\n");
        if (res == 'n' or res == 'N') return false;
        if (res == 'y' or res == 'Y') break;
        printf("Bad option! Continue (Y/n)? "); fflush(stdout);
    }
    return true;
}

bool (*pauseSim)(void) = termPause;

void banner(const char *msg)
{
    fprintf(stdout, "\n\e[33;1m%s\e[0m\n\n", msg);
}
void header(const char *msg)
{
    fprintf(stdout, "\e[33;1m%s\e[0m\n", msg);
}

/* ******************************************** */
/* The main function */
int main(int argc, char *argv[])
{
    const char *progName = basename(argv[0]); 

    /* by default, send probing to stdout */
    FILE *fout = stdout;
    soProbeOpen(stdout, 0, 0);

    /* default values for command line options */
    const char *infile = NULL;
    (void)infile; // to avoid warning
    const char *outfile = NULL;
    (void)outfile; // to avoid warning

    /* process command line options */
    int opt;
    while ((opt = getopt(argc, argv, "i:o:O:P:A:R:nbga:r:h")) != -1)
    {
        switch (opt)
        {
            case 'i':
            {
                infile = optarg;
                break;
            }
            case 'o':          // set output file
            {
                outfile = optarg;
                if ((fout = fopen(outfile, "w")) == NULL)
                {
                    fprintf(stderr, "%s: Bad argument (\"%s\"): fail opening file.\n", progName, optarg);
                    return EXIT_FAILURE;
                }
                break;
            }
            case 'O':          /* set probbing file */
            {
                soProbeFile(optarg);
                break;
            }
            case 'P':          /* set ID range to probing system */
            {
                uint32_t lower, upper;
                uint32_t cnt = 0;
                if ( (sscanf(optarg, "%d%*[,-]%d %n", &lower, &upper, &cnt) != 2) 
                        or (cnt != strlen(optarg)) )
                {
                    fprintf(stderr, "%s: Bad argument to '-p' option.\n", progName);
                    printUsage(progName);
                    return EXIT_FAILURE;
                }
                soProbeSetIDs(lower, upper);
                break;
            }
            case 'A':          /* add IDs to probe conf */
            {
                uint32_t lower, upper;
                uint32_t cnt = 0;
                if ( (sscanf(optarg, "%d%*[,-]%d %n", &lower, &upper, &cnt) != 2) 
                        or (cnt != strlen(optarg)) )
                {
                    fprintf(stderr, "%s: Bad argument to '-A' option.\n", basename(argv[0]));
                    printUsage(basename(argv[0]));
                    return EXIT_FAILURE;
                }
                soProbeAddIDs(lower, upper);
                break;
            }
            case 'R':          /* remove IDs from probe conf */
            {
                uint32_t lower, upper;
                uint32_t cnt = 0;
                if ( (sscanf(optarg, "%d-%d %n", &lower, &upper, &cnt) != 2) 
                        or (cnt != strlen(optarg)) )
                {
                    fprintf(stderr, "%s: Bad argument to '-R' option.\n", basename(argv[0]));
                    printUsage(basename(argv[0]));
                    return EXIT_FAILURE;
                }
                soProbeRemoveIDs(lower, upper);
                break;
            }
            case 'n':    // set no pause mode
            {
                pauseSim = noPause;
                break;
            }
            case 'b':  // set binary mode
            {
                soBinSetIDs(0, 999);
                break;
            }
            case 'g':  // set binary mode
            {
                soBinSetIDs(0, 0);
                break;
            }
            case 'a':          /* add IDs to probe conf */
            {
                uint32_t lower, upper;
                uint32_t cnt = 0;
                if ( (sscanf(optarg, "%d%*[,-]%d %n", &lower, &upper, &cnt) != 2) 
                        or (cnt != strlen(optarg)) )
                {
                    fprintf(stderr, "%s: Bad argument to '-A' option.\n", basename(argv[0]));
                    printUsage(basename(argv[0]));
                    return EXIT_FAILURE;
                }
                soBinAddIDs(lower, upper);
                break;
            }
            case 'r':          /* remove IDs from probe conf */
            {
                uint32_t lower, upper;
                uint32_t cnt = 0;
                if ( (sscanf(optarg, "%d-%d %n", &lower, &upper, &cnt) != 2) 
                        or (cnt != strlen(optarg)) )
                {
                    fprintf(stderr, "%s: Bad argument to '-R' option.\n", basename(argv[0]));
                    printUsage(basename(argv[0]));
                    return EXIT_FAILURE;
                }
                soBinRemoveIDs(lower, upper);
                break;
            }
            case 'h':
            {
                printUsage(progName);
                return 0;
            }
            default:
            {
                fprintf(stderr, "%s: Wrong option (\"-%c\".\n", progName, opt);
                printUsage(progName);
                return EXIT_FAILURE;
            }
        }
    }

    /* set fout stream as no buffered */
    setvbuf(fout, NULL, _IONBF, 0);

    // ========================================
    // TEST 1: Low-priority early vs High-priority late
    // ========================================
    banner("TEST 1: Does early low-priority beat late high-priority?");
    feqOpen();
    
    printf("Scenario: SUBMIT at time 1.0, WAIT_EVENT at time 2.0\n");
    printf("Question: Does time ordering beat priority?\n\n");
    
    feqInsert(2.0, WAIT_EVENT, 1);  // High priority, later time
    feqInsert(1.0, SUBMIT, 2);      // Low priority, earlier time
    
    header("Result:");
    feqPrint(stdout, true);
    printf("\n");
    
    if (feqHead->type == SUBMIT) {
        printf("✓ Confirmed: TIME ALWAYS BEATS PRIORITY\n");
    } else {
        printf("✗ Surprising: HIGH PRIORITY BEATS TIME\n");
    }
    
    feqClose();

    // ========================================
    // TEST 2: Multiple events at different times
    // ========================================
    banner("TEST 2: Mixed times and priorities");
    feqOpen();
    
    printf("Inserting:\n");
    printf("  Time 1.0: SUBMIT (low prio)\n");
    printf("  Time 2.0: WAIT_EVENT (high prio)\n");
    printf("  Time 1.0: EXIT (high prio)\n");
    printf("  Time 2.0: ADMIT (low prio)\n");
    printf("  Time 1.5: PREEMPT (high prio)\n");
    printf("  Time 1.5: ACTIVATE (low prio)\n\n");
    
    feqInsert(1.0, SUBMIT, 1);
    feqInsert(2.0, WAIT_EVENT, 2);
    feqInsert(1.0, EXIT, 3);
    feqInsert(2.0, ADMIT, 4);
    feqInsert(1.5, PREEMPT, 5);
    feqInsert(1.5, ACTIVATE, 6);
    
    header("Expected if time ALWAYS wins:");
    printf("  1.0: EXIT (high prio), SUBMIT (low prio)\n");
    printf("  1.5: PREEMPT (high prio), ACTIVATE (low prio)\n");
    printf("  2.0: WAIT_EVENT (high prio), ADMIT (low prio)\n\n");
    
    header("Actual result:");
    feqPrint(stdout, true);
    
    feqClose();

    // ========================================
    // TEST 3: Edge case - same time groups
    // ========================================
    banner("TEST 3: Multiple time groups with mixed priorities");
    feqOpen();
    
    printf("Creating 3 time groups: 1.0, 2.0, 3.0\n");
    printf("Each group has high and low priority events\n\n");
    
    // Time 3.0
    feqInsert(3.0, SUBMIT, 301);
    feqInsert(3.0, EXIT, 302);
    feqInsert(3.0, ADMIT, 303);
    
    // Time 1.0
    feqInsert(1.0, ACTIVATE, 101);
    feqInsert(1.0, WAIT_EVENT, 102);
    feqInsert(1.0, DISPATCH, 103);
    
    // Time 2.0
    feqInsert(2.0, PREEMPT, 201);
    feqInsert(2.0, SUBMIT, 202);
    feqInsert(2.0, TIMEOUT, 203);
    
    header("Expected structure:");
    printf("  Time 1.0:\n");
    printf("    WAIT_EVENT (high prio, xid=102)\n");
    printf("    ACTIVATE (low prio, xid=101)\n");
    printf("    DISPATCH (low prio, xid=103)\n");
    printf("  Time 2.0:\n");
    printf("    PREEMPT (high prio, xid=201)\n");
    printf("    TIMEOUT (high prio, xid=203)\n");
    printf("    SUBMIT (low prio, xid=202)\n");
    printf("  Time 3.0:\n");
    printf("    EXIT (high prio, xid=302)\n");
    printf("    SUBMIT (low prio, xid=301)\n");
    printf("    ADMIT (low prio, xid=303)\n\n");
    
    header("Actual result:");
    feqPrint(stdout, true);
    feqPrint(stdout, false);
    
    feqClose();

    // ========================================
    // TEST 4: Extreme case - very different times
    // ========================================
    banner("TEST 4: Extreme time differences");
    feqOpen();
    
    printf("Low priority at 0.1 vs High priority at 100.0\n\n");
    
    feqInsert(100.0, WAIT_EVENT, 1);  // High prio, much later
    feqInsert(0.1, SUBMIT, 2);         // Low prio, much earlier
    feqInsert(50.0, EXIT, 3);          // High prio, middle
    feqInsert(25.0, ADMIT, 4);         // Low prio, middle
    
    header("Result (should be strictly time-ordered):");
    feqPrint(stdout, true);
    
    feqClose();

    // ========================================
    // TEST 5: Boundary - exactly same times
    // ========================================
    banner("TEST 5: Verify priority only matters at EXACT same time");
    feqOpen();
    
    printf("Testing very close times: 1.0, 1.0001, 1.0002\n\n");
    
    feqInsert(1.0, SUBMIT, 1);
    feqInsert(1.0001, WAIT_EVENT, 2);  // Slightly later but high prio
    feqInsert(1.0, EXIT, 3);            // Same as first, but high prio
    feqInsert(1.0002, ADMIT, 4);        // Even later, low prio
    feqInsert(1.0, ACTIVATE, 5);        // Same as first, low prio
    
    header("Expected:");
    printf("  1.0: EXIT (high prio), SUBMIT (low prio), ACTIVATE (low prio)\n");
    printf("  1.0001: WAIT_EVENT\n");
    printf("  1.0002: ADMIT\n\n");
    
    header("Actual result:");
    feqPrint(stdout, true);
    
    feqClose();

    banner("═══════════════════════════════════════");
    printf("Analysis complete!\n");
    printf("\nKey question answered:\n");
    printf("Does a low-priority event at time 1.0 come before\n");
    printf("a high-priority event at time 2.0?\n");
    banner("═══════════════════════════════════════");
}
