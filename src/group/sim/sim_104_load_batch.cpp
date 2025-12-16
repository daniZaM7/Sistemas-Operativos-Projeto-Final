/*
 *  \author 121357 José Penacho
 */

#include "somm25nm.h"

#include <exception>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

namespace group
{
    /* ============================================================= */
    /* Error output macros */
    static int g_currentLine = 0;   /* Track current line of file */

#define SYNTAX_ERROR(msg) \
    fprintf(stderr, "simParse: syntax error at line %d: %s\n", g_currentLine, msg)

#define SEMANTIC_ERROR(msg) \
    fprintf(stderr, "simParse: semantic error at line %d: %s\n", g_currentLine, msg)

    /* ============================================================= */
    /* List to track already parsed JIDs */
    struct JidNode {
        uint32_t jid;
        JidNode* next;
    };

    static JidNode* jidHead = NULL;

    static void jidListAdd(uint32_t);
    static bool jidListExists(uint32_t);
    static void jidListClear(void);

    /* ============================================================= */
    /* Field parser helpers */
    static bool parseJid(char*, int*, uint32_t*);
    static bool parseSubmissionTime(char*, int*, double, double*);
    static bool parseMemSize(char*, int*, uint32_t, uint32_t*);
    static bool parseBurstProfile(char*, int*, uint32_t*, double*);

    /* File parser function */
    static bool parse_file(FILE*, uint32_t, bool);

    /* Public API */
    void simLoadBatch(FILE *fin, uint32_t maxMemSize)
    {
        if (fin == NULL)
            throw Exception(EINVAL, __func__);

        bool is_well_formed_file = parse_file(fin, maxMemSize, false);
        if (is_well_formed_file)
        {
            rewind(fin);
            parse_file(fin, maxMemSize, true);
        }
        else
        {
            throw Exception(EINVAL, __func__);
        }
    }


    /* ================== File parser function ============================*/
    static bool parse_file(FILE *fin, uint32_t maxMemSize, bool build)
    {
        char* line = NULL;
        size_t len = 0;
        double lastSubmissionTime = -1.0;
        bool success = true;
        g_currentLine = 0;

        while (getline(&line, &len, fin) != -1)
        {
            g_currentLine++;
            /* Skip blank or comment lines */
            char firstChar;
            if (sscanf(line, " %c", &firstChar) != 1 || firstChar == '%')
                continue;

            int pos = 0;
            uint32_t jid;
            if (!parseJid(line, &pos, &jid))
            {
                success = false;
                continue;
            }

            double submissionTime;
            if (!parseSubmissionTime(line, &pos, lastSubmissionTime, &submissionTime))
            {
                success = false;
                continue;
            }
            lastSubmissionTime = submissionTime;

            uint32_t memSize;
            if (!parseMemSize(line, &pos, maxMemSize, &memSize))
            {
                success = false;
                continue;
            }

            uint32_t burstCount;
            double* burstProfile = (double*)calloc(JOB_MAX_BURSTS, sizeof(double));
            if (burstProfile == NULL)
                throw Exception(errno, __func__);

            if (!parseBurstProfile(line, &pos, &burstCount, burstProfile))
            {
                success = false;
                free(burstProfile);
                continue;
            }

            if (build)
            {
                jobInsert(jid, submissionTime, memSize, burstProfile);
                feqInsert(submissionTime, SUBMIT, jid);
            }
            free(burstProfile);
        }
        free(line);

        jidListClear();

        return success;
    }


    /* ================== JID list functions ============================*/
    static void jidListAdd(uint32_t jid)
    {
        JidNode* newNode = (JidNode*)calloc(1, sizeof(JidNode));
        if (newNode == NULL)
            throw Exception(errno, __func__);

        newNode->jid = jid;
        newNode->next = jidHead;
        jidHead = newNode;
    }

    static bool jidListExists(uint32_t jid)
    {
        JidNode* current = jidHead;
        while (current != NULL)
        {
            if (current->jid == jid)
                return true;
            current = current->next;
        }

        return false;
    }

    static void jidListClear(void)
    {
        while (jidHead != NULL)
        {
            JidNode* previous = jidHead;
            jidHead = jidHead->next;
            free(previous);
        }
    }

    /* ================== Field parser helpers =============================*/
    static bool parseJid(char *line, int *pos, uint32_t *out_jid)
    {
        uint32_t jid = 0;
        /* Parse */
        int start_hex, end_hex, offset;
        if (sscanf(line + *pos, " %n%x%n %n", &start_hex, &jid, &end_hex, &offset) != 1)
        {
            SYNTAX_ERROR("wrong job id.");
            return false;
        }

        /* Validate */
        uint32_t digit_count = end_hex - start_hex;
        if (digit_count != 8)
        {
            SYNTAX_ERROR("wrong job id.");
            return false;
        }

        /* Check if we hit a ';' meaning the parsing is valid */
        if (line[*pos + offset] != ';')
        {
            SYNTAX_ERROR("wrong job id.");
            return false;
        }

        /* Validate uniqueness */
        if (jidListExists(jid))
        {
            SEMANTIC_ERROR("job id is repeated.");
            return false;
        }

        *pos += (offset + 1); /* Consume ';' we left off to check validity of parsing */
        jidListAdd(jid);
        *out_jid = jid;
        return true;
    }

    static bool parseSubmissionTime(char* line, int* pos, double lastTime, double* outTime)
    {
        double time;
        uint32_t offset;

        /* Parse */
        if (sscanf(line + *pos, " %lf %n", &time, &offset) != 1)
        {
            SYNTAX_ERROR("wrong submission time.");
            return false;
        }

        /* Check if we hit a ';' meaning the parsing is valid */
        if (line[*pos + offset] != ';')
        {
            SYNTAX_ERROR("wrong submission time.");
            return false;
        }

        /* Validate */
        if (time < 0.0)
        {
            SEMANTIC_ERROR("bad submission time.");
            return false;
        }

        if (time < lastTime)
        {
            SEMANTIC_ERROR("bad submission time.");
            return false;
        }

        *pos += (offset + 1); /* Consume ';' we left off to check validity of parsing */
        *outTime = time;
        return true;
    }

    static bool parseMemSize(char* line, int* pos, uint32_t maxMemSize,
                             uint32_t* outSize)
    {
        uint32_t size = 0;
        uint32_t offset;

        /* Parse */
        if (sscanf(line + *pos, " %i %n", &size, &offset) != 1)
        {
            SYNTAX_ERROR("wrong memory size value.");
            return false;
        }

        /* Check if we hit a ';' meaning the parsing is valid */
        if (line[*pos + offset] != ';')
        {
            SYNTAX_ERROR("wrong memory size value.");
            return false;
        }

        /* Validate */
        if (size == 0)
        {
            SEMANTIC_ERROR("bad memory size value.");
            return false;
        }

        if (size > maxMemSize)
        {
            SEMANTIC_ERROR("bad memory size value.");
            return false;
        }

        *outSize = size;
        *pos += (offset + 1); /* Consume ';' we left off to check validity of parsing */
        return true;
    }

    static bool parseBurstProfile(char* line, int* pos, uint32_t* burstCount,
                                  double* burstProfile)
    {
        *burstCount = 0;
        int offset;

        /* Parse bursts */
        while (true)
        {
            if (*burstCount >= JOB_MAX_BURSTS)
            {
                SEMANTIC_ERROR("too many bursts.");
                return false;
            }

            double burst;
            if (sscanf(line + *pos, " %lf %n", &burst, &offset) != 1)
            {
                SYNTAX_ERROR("unexpected token after profile.");
                return false;
            }

            char last_parsed_char = line[*pos + offset];
            bool end_parsing = (last_parsed_char == '\0' ||
                                last_parsed_char == '%' || 
                                last_parsed_char == '\n');
            if (end_parsing)
            {
                burstProfile[*burstCount] = burst;
                (*burstCount)++;
                break;
            }

            /* Check if we hit a ',' meaning the parsing is valid */
            if (line[*pos + offset] != ',')
            {
                SYNTAX_ERROR("unexpected token after profile.");
                return false;
            }


            burstProfile[*burstCount] = burst;
            (*burstCount)++;
            *pos += offset + 1; /* Consume the ','  */
        }
        /* Validate odd count */
        if (*burstCount % 2 != 1)
        {
            SEMANTIC_ERROR("bad number of bursts in profile.");
            return false;
        }

        /* Validate all positive */
        for (uint32_t i = 0; i < *burstCount; i++)
        {
            if (burstProfile[i] <= 0.0)
            {
                SEMANTIC_ERROR("bad burst duration.");
                return false;
            }
        }

        return true;
    }
} // end of namespace group

