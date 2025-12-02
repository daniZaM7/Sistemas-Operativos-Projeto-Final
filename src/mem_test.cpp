/*
 *  
 *  ...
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

    /* init test */
    banner(
        "╔════════════════════════════════════════════╗\n" \
        "║      MEM MODULE COMPREHENSIVE TESTS        ║\n" \
        "╚════════════════════════════════════════════╝"
    );

    // ============================================
    // TEST 1: Basic initialization
    // ============================================
    banner("TEST 1: Basic Initialization");
    printf("Initial state (should be undefined):\n");
    printf("  memBlocks: %p\n", memBlocks);
    printf("  memMinLogSize: %hu\n", memMinLogSize);
    printf("  memFreeHead: %p\n", memFreeHead);
    printf("  memOccupiedHead: %p\n", memOccupiedHead);

    uint32_t sizes[] = {4, 3, 2};
    memOpen(0, 10, sizes, 3);

    printf("\nAfter memOpen(0, 10, {4,3,2}, 3):\n");
    printf("  memBlocks: %p\n", memBlocks);
    printf("  memBlockCount: %u (expected: 9)\n", memBlockCount);
    printf("  memMinLogSize: %hu (expected: 10)\n", memMinLogSize);
    printf("  memFreeHead: %p\n", memFreeHead);
    printf("  memOccupiedHead: %p (expected: NULL)\n", memOccupiedHead);

    // if (!pauseSim()) goto end;

    // ============================================
    // TEST 2: Print after memOpen
    // ============================================
    banner("TEST 2: Print Functions After memOpen");
    
    header("=== Global (CSV) ===");
    memPrint(fout, MemPrintGlobal, true);
    
    header("=== Global (Normal) ===");
    memPrint(fout, MemPrintGlobal, false);
    
    header("=== Free Only (CSV) ===");
    memPrint(fout, MemPrintFree, true);
    
    header("=== Free Only (Normal) ===");
    memPrint(fout, MemPrintFree, false);
    
    header("=== Occupied Only (CSV) ===");
    memPrint(fout, MemPrintOccupied, true);
    
    header("=== Occupied Only (Normal) ===");
    memPrint(fout, MemPrintOccupied, false);

    // if (!pauseSim()) goto end;

    // ============================================
    // TEST 3: Basic allocations
    // ============================================
    banner("TEST 3: Basic Memory Allocations");
    
    printf("Allocating:\n");
    printf("  PID 1: size 2048 (needs 2KB block)\n");
    uint32_t idx1 = memAlloc(1, 1 << 11);
    printf("    -> Allocated at index %u\n", idx1);
    
    printf("  PID 2: size 256 (needs 1KB block)\n");
    uint32_t idx2 = memAlloc(2, 1 << 8);
    printf("    -> Allocated at index %u\n", idx2);
    
    printf("  PID 3: size 16 (needs 1KB block)\n");
    uint32_t idx3 = memAlloc(3, 1 << 4);
    printf("    -> Allocated at index %u\n", idx3);
    
    printf("  PID 4: size 16384 (needs 16KB block, should fail)\n");
    uint32_t idx4 = memAlloc(4, 1 << 14);
    printf("    -> Allocated at index %u (expected: 0)\n", idx4);

    header("State after allocations:");
    memPrint(fout, MemPrintGlobal, false);

    // if (!pauseSim()) goto end;

    // ============================================
    // TEST 4: Biggest free block
    // ============================================
    banner("TEST 4: memBiggestFreeBlock Function");
    
    uint32_t biggest = memBiggestFreeBlock();
    printf("Biggest free block: %u bytes\n", biggest);
    printf("Expected: 4096 (4KB)\n");

    // if (!pauseSim()) goto end;

    // ============================================
    // TEST 5: Memory exhaustion
    // ============================================
    banner("TEST 5: Memory Exhaustion Test");
    
    printf("Attempting to allocate all remaining blocks...\n");
    uint32_t allocated_count = 3;  // Already allocated 3
    for (uint32_t pid = 5; pid < 20; pid++) {
        uint32_t idx = memAlloc(pid, 1024);
        if (idx == 0) {
            printf("  PID %u: Allocation failed (memory exhausted)\n", pid);
            break;
        }
        allocated_count++;
        printf("  PID %u: Allocated at index %u\n", pid, idx);
    }
    
    printf("\nTotal blocks allocated: %u / %u\n", allocated_count, memBlockCount);
    
    header("State after exhaustion:");
    memPrint(fout, MemPrintFree, false);
    
    biggest = memBiggestFreeBlock();
    printf("\nBiggest free block: %u bytes (expected: 0)\n", biggest);

    // if (!pauseSim()) goto end;

    // ============================================
    // TEST 6: Free some blocks
    // ============================================
    banner("TEST 6: Freeing Memory Blocks");
    
    printf("Freeing all occupied blocks except the first...\n");
    struct MemNode* current = memOccupiedHead->next;
    while (current != NULL)
    {
        uint32_t addr = current->addr;
        uint16_t pid = current->pid;
        current = current->next;  // Move to next before freeing
        
        printf("  Freeing block at addr 0x%08x (PID %u)\n", addr, pid);
        memFree(addr);
    }

    header("State after freeing:");
    memPrint(fout, MemPrintGlobal, false);
    
    biggest = memBiggestFreeBlock();
    printf("\nBiggest free block: %u bytes\n", biggest);

    // if (!pauseSim()) goto end;

    // ============================================
    // TEST 7: Reallocation after free
    // ============================================
    banner("TEST 7: Reallocation After Free");
    
    printf("Allocating new blocks to reuse freed memory...\n");
    printf("  PID 20: size 2048\n");
    uint32_t idx20 = memAlloc(20, 2048);
    printf("    -> Allocated at index %u\n", idx20);
    
    printf("  PID 21: size 4096\n");
    uint32_t idx21 = memAlloc(21, 4096);
    printf("    -> Allocated at index %u\n", idx21);

    header("State after reallocation:");
    memPrint(fout, MemPrintGlobal, false);

    // if (!pauseSim()) goto end;

    // ============================================
    // TEST 8: List ordering verification
    // ============================================
    banner("TEST 8: List Ordering Verification");
    
    header("Free list (should be sorted by logSize):");
    current = memFreeHead;
    uint16_t prevLogSize = 0;
    uint32_t freeCount = 0;
    while (current != NULL) {
        printf("  Block at 0x%08x: logSize=%u", current->addr, current->logSize);
        if (current->logSize < prevLogSize) {
            printf(" [ERROR: NOT SORTED!]");
        }
        printf("\n");
        prevLogSize = current->logSize;
        current = current->next;
        freeCount++;
    }
    printf("Total free blocks: %u\n", freeCount);
    
    header("Occupied list (should be sorted by address):");
    current = memOccupiedHead;
    uint32_t prevAddr = 0;
    uint32_t occCount = 0;
    while (current != NULL) {
        printf("  Block at 0x%08x: PID=%u", current->addr, current->pid);
        if (current->addr < prevAddr) {
            printf(" [ERROR: NOT SORTED!]");
        }
        printf("\n");
        prevAddr = current->addr;
        current = current->next;
        occCount++;
    }
    printf("Total occupied blocks: %u\n", occCount);

    // if (!pauseSim()) goto end;

    // ============================================
    // TEST 9: Error handling
    // ============================================
    banner("TEST 9: Error Handling Tests");
    
    header("Test 9.1: Allocate with PID=0 (should throw exception)");
    try {
        memAlloc(0, 1024);
        printf("  [ERROR: Should have thrown exception!]\n");
    } catch (Exception& e) {
        printf("  ✓ Exception caught: %s\n", e.what());
    }
    
    header("Test 9.2: Allocate with size=0 (should throw exception)");
    try {
        memAlloc(100, 0);
        printf("  [ERROR: Should have thrown exception!]\n");
    } catch (Exception& e) {
        printf("  ✓ Exception caught: %s\n", e.what());
    }
    
    header("Test 9.3: Free invalid address (should throw exception)");
    try {
        memFree(0xDEADBEEF);
        printf("  [ERROR: Should have thrown exception!]\n");
    } catch (Exception& e) {
        printf("  ✓ Exception caught: %s\n", e.what());
    }

    // if (!pauseSim()) goto end;

    // ============================================
    // TEST 10: Edge cases
    // ============================================
    banner("TEST 10: Edge Cases");
    
    // Clean up current state
    current = memOccupiedHead;
    while (current != NULL) {
        uint32_t addr = current->addr;
        current = current->next;
        memFree(addr);
    }
    
    header("Test 10.1: Single byte allocation");
    printf("  Allocating 1 byte (should use smallest block)...\n");
    uint32_t idxByte = memAlloc(50, 1);
    printf("  -> Got block of size %u at index %u\n", 
           1 << memBlocks[idxByte].logSize, idxByte);
    memFree(memBlocks[idxByte].addr);
    
    header("Test 10.2: Exact size allocation");
    printf("  Allocating exactly 1024 bytes...\n");
    uint32_t idxExact = memAlloc(51, 1024);
    printf("  -> Got block of logSize %u at index %u\n", 
           memBlocks[idxExact].logSize, idxExact);
    memFree(memBlocks[idxExact].addr);
    
    header("Test 10.3: Size just over boundary");
    printf("  Allocating 1025 bytes (needs 2KB block)...\n");
    uint32_t idxOver = memAlloc(52, 1025);
    printf("  -> Got block of size %u at index %u\n", 
           1 << memBlocks[idxOver].logSize, idxOver);
    memFree(memBlocks[idxOver].addr);

    // if (!pauseSim()) goto end;

    // ============================================
    // TEST 11: Configuration with gaps
    // ============================================
    banner("TEST 11: Configuration With Size Gaps");
    
    memClose();
    
    printf("Opening with sizes {2, 0, 3, 0, 1} (gaps at 2KB and 8KB)\n");
    uint32_t gappedSizes[] = {2, 0, 3, 0, 1};
    memOpen(0x10000, 10, gappedSizes, 5);
    
    printf("Total blocks: %u (expected: 6)\n", memBlockCount);
    
    header("Available blocks:");
    memPrint(fout, MemPrintFree, false);
    
    printf("\nTrying to allocate 2KB (gap - should use 4KB)...\n");
    uint32_t idxGap = memAlloc(60, 2048);
    if (idxGap != 0) {
        printf("  -> Got block of size %u at index %u\n", 
               1 << memBlocks[idxGap].logSize, idxGap);
    } else {
        printf("  -> Allocation failed\n");
    }

    // if (!pauseSim()) goto end;

    // ============================================
    // TEST 12: Final cleanup test
    // ============================================
// end:
    banner("TEST 12: Final Cleanup (memClose)");

    printf("Before memClose:\n");
    printf("  memBlocks: %p\n", memBlocks);
    printf("  memBlockCount: %u\n", memBlockCount);

    memClose();

    printf("\nAfter memClose:\n");
    printf("  memBlocks: %p (expected: %p)\n", memBlocks, MEM_UNDEF_NODE);
    printf("  memBlockCount: %u (expected: 0)\n", memBlockCount);
    printf("  memMinLogSize: %hu (expected: 0)\n", memMinLogSize);
    printf("  memFreeHead: %p (expected: %p)\n", memFreeHead, MEM_UNDEF_NODE);
    printf("  memOccupiedHead: %p (expected: %p)\n", memOccupiedHead, MEM_UNDEF_NODE);

    banner("═══════════════════════════════════════");
    printf("\e[32;1m✓ ALL TESTS COMPLETED!\e[0m\n");
    banner("═══════════════════════════════════════");

    return EXIT_SUCCESS;
}
