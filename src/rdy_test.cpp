/*
 *  \author João Pedro Nunes Vieira
 *  \nmec 50458
 *  \data 25-11-2025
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

// ################################################################
// Simple RDY module for testing:
//  -> Checks the ready queue (RDY).
//  -> Opens the module, inserts a few processes, retrieves them,
// prints the queue state and closes the module.
// ################################################################
//
// ################################################################
// PRINT HELP MESSAGE:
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

// ################################################################
//
// ################################################################
// MAIN FUNCTION:
int main(int argc, char *argv[])
{
    const char *progName = basename(argv[0]);

    // By default: send probing to stdout
    FILE *fout = stdout;
    soProbeOpen(stdout, 0, 0);

    // Default values for command line options
    const char *infile = NULL;
    (void)infile; // to avoid warning
    const char *outfile = NULL;
    (void)outfile; // to avoid warning

    // Processing command line options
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
            case 'o': // set output file
            {
                outfile = optarg;
                if ((fout = fopen(outfile, "w")) == NULL)
                {
                    fprintf(stderr, "%s: Bad argument (\"%s\"): fail opening file.\n", progName, optarg);
                    return EXIT_FAILURE;
                }
                break;
            }
            case 'O': // set probbing file
            {
                soProbeFile(optarg);
                break;
            }
            case 'P': // Set ID range to probing system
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
            case 'A': // Add IDs to probe configuration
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
            case 'R': // Remove IDs fom probe configuration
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
            case 'n': // Set no pause mode
            {
                pauseSim = noPause;
                break;
            }
            case 'b': // Set binary mode
            {
                soBinSetIDs(0, 999);
                break;
            }
            case 'g': // Set binary mode
            {
                soBinSetIDs(0, 0);
                break;
            }
            case 'a': // Add IDs to probe configuration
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
            case 'r': // Remove IDs from probe config.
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



    // Set fout stream as no buffered
    setvbuf(fout, NULL, _IONBF, 0);

    // ################################################################
    // ################################################################
    // TEST START:
    // ###########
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
        // ##################################
        // TEST rdyOpen: start the RDY module
        // ##################################

        banner(
            "=========================================\n" \
            "================ Test rdyOpen ===========\n" \
            "========================================="
        );
        printf("rdyHead: %p\n", rdyHead);
        printf("Policy: %d\n", policy);
        rdyOpen((RdySchedulingPolicy) policy);
        printf("rdyHead: %p\n", rdyHead);

        // Print the queue when it is empty
        header("Printing internal state in CSV mode");
        rdyPrint(stdout, true);
        header("Printing internal state in normal mode");
        rdyPrint(stdout);



        // ##########################################################
        // TEST rdyInsert: add 4 processes with different burst times
        // ##########################################################
        // NOTE: Insert entries sorted by runTime (acording to the policy).

        banner(
            "=========================================\n" \
            "============== Test rdyInsert ===========\n" \
            "========================================="
        );
        rdyInsert(1, 2.3, 4.0);
        rdyInsert(2, 3.1, 2.5);
        rdyInsert(3, 4.2, 1.2);
        rdyInsert(4, 5.6, 3.1);

        // Print current internal state
        header("Printing internal state in CSV mode");
        rdyPrint(stdout, true);
        header("Printing internal state in normal mode");
        rdyPrint(stdout);




        // ####################################
        // TEST rdyRetrieve: "remove" processes
        // ####################################
        // NOTE: calling rdyRetrieve with a realistic
        // current time so HRRN works!
        // FORMULA: wait = curTime - queueTime

        banner(
            "=========================================\n" \
            "============ Test rdyRetrieve ===========\n" \
            "========================================="
        );
        uint16_t retrieved_pid;

        // rdyRetrieve expects the current time (double).
        // IMPORTANT NOTE: This curTime is greater than all queue time values inserted above!
        double curTime = 6.0;
        for (uint32_t i = 0; i < 5; i++)
        {
            retrieved_pid = rdyRetrieve(curTime);
            printf("Retrieved pid: %u\n", retrieved_pid);
        }

        // Print current internal state
        header("Printing internal state in CSV mode");
        rdyPrint(stdout, true);
        header("Printing internal state in normal mode");
        rdyPrint(stdout);

        // ##############
        // TEST rdyClose:
        // ##############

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
