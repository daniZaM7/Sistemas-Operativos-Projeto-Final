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
#include <math.h>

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
           "  -p num         --- set number of processors (default: 1)\n"
           "  -c policy      --- set scheduling policy: SPN, HRRN, SRT (default: SPN)\n"
           "  -s num         --- set number of simulation steps (0=run to end, default: 0)\n"
           "  -m modules     --- print modules (j=JOB,p=PCT,f=FEQ,r=RDY,s=SWP,m=MEM,a=ALL)\n"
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

    /* simulation parameters with default values */
    SimParameters params;
    params.processorCount = 1;
    params.basePid = 1000;
    params.maxPids = 100;
    params.schedulingPolicy = SPN;
    params.swappingPolicy = FirstFit;
    params.memInitAddr = 0x10000;
    params.memMinLogSize = 8;
    params.memSizes = NULL;
    params.memSizesCount = 0;
    
    /* default memory sizes */
    uint32_t defaultMemSizes[] = {0x10000, 0x20000, 0x40000};
    params.memSizes = defaultMemSizes;
    params.memSizesCount = 3;

    /* number of simulation steps (0 = run to completion) */
    uint32_t simSteps = 0;
    
    /* print flags */
    uint32_t printFlags = SimPrintAll;

    /* process command line options */
    int opt;
    while ((opt = getopt(argc, argv, "i:o:O:P:A:R:bga:r:p:c:s:m:nh")) != -1)
    {
        switch (opt)
        {
            case 'i':   /* input file */
            {
                infile = optarg;
                break;
            }
            case 'o':   /* log file */
            {
                outfile = optarg;
                if ((fout = fopen(outfile, "w")) == NULL)
                {
                    fprintf(stderr, "%s: Bad argument (\"%s\"): fail opening file.\n", progName, optarg);
                    return EXIT_FAILURE;
                }
                break;
            }
            case 'O':   /* probing file */
            {
                soProbeFile(optarg);
                break;
            }
            case 'P':   /* set probe ID range */
            {
                uint32_t lower, upper;
                uint32_t cnt = 0;
                if ( (sscanf(optarg, "%d%*[,-]%d %n", &lower, &upper, &cnt) != 2) 
                        or (cnt != strlen(optarg)) )
                {
                    fprintf(stderr, "%s: Bad argument to '-P' option.\n", progName);
                    printUsage(progName);
                    return EXIT_FAILURE;
                }
                soProbeSetIDs(lower, upper);
                break;
            }
            case 'A':   /* add range of IDs to probe configuration */
            {
                uint32_t lower, upper;
                uint32_t cnt = 0;
                if ( (sscanf(optarg, "%d%*[,-]%d %n", &lower, &upper, &cnt) != 2) 
                        or (cnt != strlen(optarg)) )
                {
                    fprintf(stderr, "%s: Bad argument to '-A' option.\n", progName);
                    printUsage(progName);
                    return EXIT_FAILURE;
                }
                soProbeAddIDs(lower, upper);
                break;
            }
            case 'R':   /* remove range of IDs from probe configuration */
            {
                uint32_t lower, upper;
                uint32_t cnt = 0;
                if ( (sscanf(optarg, "%d-%d %n", &lower, &upper, &cnt) != 2) 
                        or (cnt != strlen(optarg)) )
                {
                    fprintf(stderr, "%s: Bad argument to '-R' option.\n", progName);
                    printUsage(progName);
                    return EXIT_FAILURE;
                }
                soProbeRemoveIDs(lower, upper);
                break;
            }
            case 'b':   /* set bin selection map to 100-799 */
            {
                soBinSetIDs(100, 799);
                break;
            }
            case 'g':   /* set bin selection map to 0-0 */
            {
                soBinSetIDs(0, 0);
                break;
            }
            case 'a':   /* add range of IDs to bin selection map */
            {
                uint32_t lower, upper;
                uint32_t cnt = 0;
                if ( (sscanf(optarg, "%d%*[,-]%d %n", &lower, &upper, &cnt) != 2) 
                        or (cnt != strlen(optarg)) )
                {
                    fprintf(stderr, "%s: Bad argument to '-a' option.\n", progName);
                    printUsage(progName);
                    return EXIT_FAILURE;
                }
                soBinAddIDs(lower, upper);
                break;
            }
            case 'r':   /* remove range of IDs from bin selection map */
            {
                uint32_t lower, upper;
                uint32_t cnt = 0;
                if ( (sscanf(optarg, "%d-%d %n", &lower, &upper, &cnt) != 2) 
                        or (cnt != strlen(optarg)) )
                {
                    fprintf(stderr, "%s: Bad argument to '-r' option.\n", progName);
                    printUsage(progName);
                    return EXIT_FAILURE;
                }
                soBinRemoveIDs(lower, upper);
                break;
            }
            case 'p':   /* number of processors */
            {
                uint32_t cnt = 0;
                if ( (sscanf(optarg, "%u %n", &params.processorCount, &cnt) != 1) 
                        or (cnt != strlen(optarg)) )
                {
                    fprintf(stderr, "%s: Bad argument to '-p' option.\n", progName);
                    printUsage(progName);
                    return EXIT_FAILURE;
                }
                break;
            }
            case 'c':   /* scheduling policy */
            {
                if (strcmp(optarg, "SPN") == 0)
                    params.schedulingPolicy = SPN;
                else if (strcmp(optarg, "HRRN") == 0)
                    params.schedulingPolicy = HRRN;
                else if (strcmp(optarg, "SRT") == 0)
                    params.schedulingPolicy = SRT;
                else
                {
                    fprintf(stderr, "%s: Invalid scheduling policy '%s'\n", progName, optarg);
                    printUsage(progName);
                    return EXIT_FAILURE;
                }
                break;
            }
            case 's':   /* number of simulation steps */
            {
                uint32_t cnt = 0;
                if ( (sscanf(optarg, "%u %n", &simSteps, &cnt) != 1) 
                        or (cnt != strlen(optarg)) )
                {
                    fprintf(stderr, "%s: Bad argument to '-s' option.\n", progName);
                    printUsage(progName);
                    return EXIT_FAILURE;
                }
                break;
            }
            case 'm':   /* print module selection */
            {
                printFlags = 0;
                if (strchr(optarg, 'j') != NULL) printFlags |= SimPrintJob;
                if (strchr(optarg, 'p') != NULL) printFlags |= SimPrintPct;
                if (strchr(optarg, 'f') != NULL) printFlags |= SimPrintFeq;
                if (strchr(optarg, 'r') != NULL) printFlags |= SimPrintRdy;
                if (strchr(optarg, 's') != NULL) printFlags |= SimPrintSwp;
                if (strchr(optarg, 'm') != NULL) printFlags |= SimPrintMemGlobal;
                if (strchr(optarg, 'a') != NULL) printFlags = SimPrintAll;
                break;
            }
            case 'n':   /* run without pause */
            {
                pauseSim = noPause;
                break;
            }
            case 'h':   /* help */
            {
                printUsage(progName);
                return EXIT_SUCCESS;
            }
            default:
            {
                fprintf(stderr, "%s: Wrong option (\"-%c\").\n", progName, opt);
                printUsage(progName);
                return EXIT_FAILURE;
            }
        }
    }

    /* set fout stream as no buffered */
    setvbuf(fout, NULL, _IONBF, 0);

    try
    {
        /* ====================================== */
        banner("Starting the SIM module");
        simOpen(&params);

        /* ====================================== */
        banner("Test simPrint when all queues are empty");
        simPrint(fout, printFlags);
        if (pauseSim() == false) return EXIT_SUCCESS;

        /* ====================================== */
        banner("Filling JOB and FEQ queues");
        struct { double profile[JOB_MAX_BURSTS]; } burstProfile;
        burstProfile = {{100.0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};
        jobInsert(0x12345678, 0.0, 0x10000, burstProfile.profile);
        feqInsert(0.0, SUBMIT, 0x12345678);
        burstProfile = {{50.0, 20.0, 60.0, 0, 0, 0, 0, 0, 0, 0, 0}};
        jobInsert(0xabcdef00, 5.0, 0x20000, burstProfile.profile);
        feqInsert(5.0, SUBMIT, 0xabcdef00);
        fprintf(fout, "After inserting jobs:\n");
        simPrint(fout, printFlags);
        if (pauseSim() == false) return EXIT_SUCCESS;

        /* ====================================== */
        banner("Testing simStepSubmit (1st SUBMIT event)");
        simStep(false);
        fprintf(fout, "After simStepSubmit (PID 1000 created):\n");
        simPrint(fout, printFlags);
        if (pauseSim() == false) return EXIT_SUCCESS;

        /* ====================================== */
        banner("Testing simStepAdmit (1st ADMIT event)");
        simStep(false);
        fprintf(fout, "After simStepAdmit (PID 1000 goes to S_READY):\n");
        simPrint(fout, printFlags);
        if (pauseSim() == false) return EXIT_SUCCESS;

        /* ====================================== */
        banner("Testing simStepSubmit (2nd SUBMIT event)");
        simStep(false);
        fprintf(fout, "After simStepSubmit (PID 1001 created):\n");
        simPrint(fout, printFlags);
        if (pauseSim() == false) return EXIT_SUCCESS;

        /* ====================================== */
        banner("Testing simStepAdmit (2nd ADMIT event)");
        simStep(false);
        fprintf(fout, "After simStepAdmit (PID 1001 goes to S_READY):\n");
        simPrint(fout, printFlags);
        if (pauseSim() == false) return EXIT_SUCCESS;

        /* ====================================== */
        banner("Testing simRun (run remaining steps)");
        if (simSteps > 0)
        {
            fprintf(fout, "Running %u more steps:\n", simSteps);
            simRun(simSteps, false);
        }
        else
        {
            fprintf(fout, "Running to completion:\n");
            simRun(0, false);
        }
        simPrint(fout, printFlags);
        if (pauseSim() == false) return EXIT_SUCCESS;

        /* ====================================== */
        banner("Final state before closing");
        simPrint(fout, printFlags);
        if (pauseSim() == false) return EXIT_SUCCESS;

        /* ====================================== */
        banner("Close and end the SIM module");
        simClose(true);
    }
    catch (Exception &e)
    {
        fprintf(stderr, "%s: Exception: %s\n", progName, e.what());
        if (outfile != NULL && fout != stdout)
            fclose(fout);
        return EXIT_FAILURE;
    }

    /* close files */
    if (outfile != NULL && fout != stdout)
        fclose(fout);

    banner("Bye!");
    return EXIT_SUCCESS;
}
