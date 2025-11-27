/*
 *  \author: Marta Almeida - 108467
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

    /* init test */
    banner("Starting the PCT module");
    pctOpen(10, 5);

    /* test pctPrint when PCT is empty */
    banner("Printing PCT in CSV mode");
    pctPrint(fout, true);
    banner("Printing PCT in normal mode");
    pctPrint(fout);

    /* test pctNew, creating processes */
    banner("Creating processes");
    uint16_t pid1 = pctNew(0x12345678);
    fprintf(fout, "Created process with PID=%u for job 0x12345678\n", pid1);
    uint16_t pid2 = pctNew(0xabcdef00);
    fprintf(fout, "Created process with PID=%u for job 0xabcdef00\n", pid2);
    uint16_t pid3 = pctNew(0xa0b1c2d3);
    fprintf(fout, "Created process with PID=%u for job 0xa0b1c2d3\n", pid3);

    /* test pctPrint with processes */
    banner("Printing PCT in CSV mode");
    pctPrint(fout, true);
    banner("Printing PCT in normal mode");
    pctPrint(fout);

    /* test pctGet, getting field values */
    banner("Getting field values from process");
    uint32_t jid;
    pctGet(pid1, PctJid, &jid);
    fprintf(fout, "PID %u -> JID: 0x%08x\n", pid1, jid);
    uint32_t memAddr;
    pctGet(pid1, PctMemAddr, &memAddr);
    fprintf(fout, "PID %u -> memAddr: 0x%08x\n", pid1, memAddr);
    PctProcessState state;
    pctGet(pid1, PctState, &state);
    fprintf(fout, "PID %u -> state: %d (NEW=%d)\n", pid1, state, NEW);

    /* test pctSet, setting field values */
    banner("Setting field values");
    uint32_t newMemAddr = 0x10000;
    pctSet(pid1, PctMemAddr, &newMemAddr);
    fprintf(fout, "Set memAddr of PID %u to 0x%08x\n", pid1, newMemAddr);
    PctProcessState newState = READY;
    pctSet(pid1, PctState, &newState);
    fprintf(fout, "Set state of PID %u to READY\n", pid1);
    pctSet(pid2, PctMemAddr, &newMemAddr);
    newState = RUNNING;
    pctSet(pid2, PctState, &newState);
    fprintf(fout, "Set PID %u to RUNNING with memAddr 0x%08x\n", pid2, newMemAddr);

    /* test pctPrint after modifications */
    banner("Printing PCT after modifications in CSV mode");
    pctPrint(fout, true);
    banner("Printing PCT after modifications in normal mode");
    pctPrint(fout);

    /* test pctGet, verifying changes */
    banner("Verifying changes");
    pctGet(pid1, PctMemAddr, &memAddr);
    pctGet(pid1, PctState, &state);
    fprintf(fout, "PID %u -> memAddr: 0x%08x, state: %d (READY=%d)\n", 
           pid1, memAddr, state, READY);

    /* test filling remaining slots */
    banner("Filling remaining slots");
    uint16_t pid4 = pctNew(0xdeadbeef);
    fprintf(fout, "Created process with PID=%u for job 0xdeadbeef\n", pid4);
    
    banner("Testing PCT full condition");
    try 
    {
        uint16_t pid5 = pctNew(0xcafebabe);
        fprintf(fout, "ERROR: Should have thrown exception! Created PID=%u\n", pid5);
    }
    catch (Exception &e)
    {
        fprintf(fout, "Correctly caught exception: %s\n", e.what());
        fprintf(fout, "PCT is full - no more slots available!\n");
    }

    banner("Printing full PCT in normal mode");
    pctPrint(fout);

    /* end simulation */
    banner("Close and end the PCT module");
    pctClose();

    banner("Bye!");
}
