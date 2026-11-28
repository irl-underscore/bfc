#include "bfc.h"

#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>

static InstructionInfo getInfo(char c)
{
    static InstructionInfo instructionInfoTable[256] = {
        ['+'] = { .kind = INSTRUCTION_ADD, .val.increment = 1 },
        ['-'] = { .kind = INSTRUCTION_ADD, .val.increment = -1 },
        [','] = { .kind = INSTRUCTION_IN },
        ['.'] = { .kind = INSTRUCTION_OUT },
    };

    return instructionInfoTable[(uint8_t)c];
}

static InstructionNode *parseLoop(char **buf, InstructionNode *oLastNode)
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
        ERR("unmatched [");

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
            ERR("unmatched ]");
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
