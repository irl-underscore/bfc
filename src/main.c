#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <error.h>
#include <errno.h>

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

int input;
char *inputBuf;
struct stat inputStatBuf;

char *program;

InstructionInfo getInfo(char c)
{
    static InstructionInfo instructionInfoTable[256] = {
        ['+'] = { .kind = INSTRUCTION_ADD, .val.increment = 1 },
        ['-'] = { .kind = INSTRUCTION_ADD, .val.increment = -1 },
        [','] = { .kind = INSTRUCTION_IN },
        ['.'] = { .kind = INSTRUCTION_OUT },
    };

    return instructionInfoTable[(uint8_t)c];
}

InstructionNode *parseLoop(char **buf, InstructionNode *oLastNode)
{
    bool success = false;
    InstructionNode *rootNode = malloc(sizeof(InstructionNode));
    rootNode->info.kind = INSTRUCTION_LOOP;
    InstructionNode *currentNode = NULL;
    InstructionNode *lastNode = rootNode;
    char *c = *buf;
    char *start = *buf;
    while (*c != '\0')
    {
        if (*c == '[')
        {
            c++;
            lastNode = parseLoop(&c, lastNode);
            continue;
        } else if (*c == ']')
        {
            c++;
            success = true;
            break;
        }

        InstructionInfo info = getInfo(*c);
        if (info.kind == 0)
        {
            c++; // :)
            continue;
        }

        currentNode = malloc(sizeof(InstructionNode));
        currentNode->info = info;
        if (!rootNode)
            rootNode = currentNode;
        else
            lastNode->next = currentNode;

        lastNode = currentNode;
        c++; // :)
    }

    rootNode->info.val.loopLength = (uintptr_t)c - (uintptr_t)start;
    if (oLastNode)
        oLastNode->next = rootNode;

    *buf = c;
    if (success != true)
        fprintf(stderr, "%s: Error unamtched [\n", program);

    return currentNode;
}

InstructionNode *parse(char *buf)
{
    InstructionNode *rootNode = NULL;
    InstructionNode *currentNode = NULL;
    InstructionNode *lastNode = NULL;
    char *c = buf;
    while (*c != '\0')
    {
        if (*c == '[')
        {
            c++;
            lastNode = parseLoop(&c, lastNode);
            continue;
        } else if (*c == ']')
        {
            fprintf(stderr, "%s: Error unmatched [\n", program);
            c++;
            continue;
        }

        InstructionInfo info = getInfo(*c);
        if (info.kind == 0)
        {
            c++; // :)
            continue;
        }

        currentNode = malloc(sizeof(InstructionNode));
        currentNode->info = info;
        if (!rootNode)
            rootNode = currentNode;
        else
            lastNode->next = currentNode;

        lastNode = currentNode;
        c++; // :)
    }

    return rootNode;
}

int main(int argc, char **argv)
{
    (void)argc;
    program = argv[0];
    input = open("test.bf", O_RDONLY);
    if (input == -1)
    {
        error(0, errno, "test.bf");
        return EXIT_FAILURE;
    }

    fstat(input, &inputStatBuf);
    inputBuf = malloc(inputStatBuf.st_size + 1);
    if (!inputBuf)
    {
        error(0, errno, "allocation error");
        return EXIT_FAILURE;
    }

    (void)read(input, inputBuf, inputStatBuf.st_size);
    inputBuf[inputStatBuf.st_size] = '\0';
    close(input);
    InstructionNode *rootNode = parse(inputBuf);
    (void)rootNode;
    return EXIT_SUCCESS;
}
