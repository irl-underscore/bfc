#ifndef BFC_H
#define BFC_H
#include <stdint.h>

#define PROGRAM_NAME "bfc"

#define ERR_FMT(msg, ...) fprintf(stderr, "%s: " msg, program, __VA_ARGS__)
#define ERR(msg) fprintf(stderr, "%s: %s", program, msg)

/*
 * parser.c
 */

typedef enum InstructionKind_e
{
    INSTRUCTION_ADD = 1,   // +/-
    INSTRUCTION_LOOP,      // [/]
    INSTRCUTION_SHIFT,     // </>
    INSTRUCTION_IN,        // ,
    INSTRUCTION_OUT        // .
} InstructionKind;

typedef struct InstructionInfo_s
{
    InstructionKind kind;
    union
    {
        int32_t increment; // for add and shift
        uint32_t loopLength;
    } val;
} InstructionInfo;

typedef struct InstructionNode_s
{
    InstructionInfo info;
    struct InstructionNode_s *next;

} InstructionNode;

extern const char *program;
extern const char *inputFile;

InstructionNode *parse(char *buf);

#endif /* BFC_H */
