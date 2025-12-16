/*
 *  \author João Pedro Nunes Vieira
 *  \nmec 50458
 *  \data 25-11-2025
 */ 

#include "rdy.h"
#include "exception.h"

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

namespace group
{
    uint16_t rdyRetrieve(double curTime)
    {
        // If the list is empty, 0 must be returned;
        if (rdyIsEmpty()) {
            return 0;
        }

        // By default, take the head
        RdyNode *bestPrev = NULL;      // node before the chosen node 
        RdyNode *bestNode = rdyHead;   // chosen node

        if (rdyPolicy == HRRN) {
            // Scan list to find highest response ratio
            RdyNode *prev = NULL;
            RdyNode *curr = rdyHead;

            double bestRatio = -1.0;

            while (curr != NULL) {
                double wait = curTime - curr->queueTime;
                // CORREÇÃO: não forçar wait a 0, deixar negativo se ainda não chegou
                // O ratio será negativo mas isso é correto para processos que ainda não chegaram
                
                double ratio = (wait + curr->runTime) / curr->runTime;

                if (ratio > bestRatio) {
                    bestRatio = ratio;
                    bestPrev  = prev;
                    bestNode  = curr;
                }

                prev = curr;
                curr = curr->next;
            }
        }
        // else, its SPN or SRT. In this case: 
        // bestNode = head 
        // bestPrev = NULL

        // Retrieve bestNode from list
        if (bestPrev == NULL) { 
            rdyHead = bestNode->next; // best node is at head
        } else {
            bestPrev->next = bestNode->next; 
        }

        uint16_t pid = bestNode->pid;
        free(bestNode);

        return pid;
    }

} // namespace group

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

    /* init test */
    banner(
        "=========================================\n" \
        "======= Starting the RDY module =========\n" \
        "=========================================\n" \
        " For this module we will test several scheduling strategies"
    );

    /* TODO:
     * Seems like SRT policy is not implemented yet, let's leave it out for now
     * Policy HRRN does not retrieve all processes for some reason
     */
    for (int policy = SPN; policy < SRT; policy++)
    {
        /* test rdyOpen */
        banner(
            "=========================================\n" \
            "================ Test rdyOpen ===========\n" \
            "========================================="
        );
        printf("rdyHead: %p\n", rdyHead);
        printf("Policy: %d\n", policy);
        rdyOpen((RdySchedulingPolicy) policy);
        printf("rdyHead: %p\n", rdyHead);

        /* test rdyPrint when RDY list is empty */
        header("Printing internal state in CSV mode");
        rdyPrint(stdout, true);
        header("Printing internal state in normal mode");
        rdyPrint(stdout);

        /* test rdyInsert */
        banner(
            "=========================================\n" \
            "============== Test rdyInsert ===========\n" \
            "========================================="
        );
        rdyInsert(1, 2.3, 4.0);
        rdyInsert(2, 3.1, 2.5);
        rdyInsert(3, 4.2, 1.2);
        rdyInsert(4, 5.6, 3.1);

        /* Print current internal state */
        header("Printing internal state in CSV mode");
        rdyPrint(stdout, true);
        header("Printing internal state in normal mode");
        rdyPrint(stdout);

        /* test rdyInsert */
        banner(
            "=========================================\n" \
            "============ Test rdyRetrieve ===========\n" \
            "========================================="
        );
        uint16_t retrieved_pid;

        for (uint32_t i = 0; i < 5; i++)
        {
            retrieved_pid = rdyRetrieve(i);
            printf("Retrieved pid: %u\n", retrieved_pid);
        }

        /* Print current internal state */
        header("Printing internal state in CSV mode");
        rdyPrint(stdout, true);
        header("Printing internal state in normal mode");
        rdyPrint(stdout);

        banner(
            "=========================================\n" \
            "============ Test rdyClose ==============\n" \
            "========================================="
        );

        rdyClose();
        printf("rdyHead: %p\n", rdyHead);

    }

    header("Bye!");
}
