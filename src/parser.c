#include "bfc.h"

#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>

static bool _success;

static InstructionNode *_rootNode = NULL;
static InstructionNode *_lastNode = NULL;
static InstructionNode *_currentNode = NULL;

static char *_cursor = NULL;

static InstructionInfo _getInfo(char c)
{
    static InstructionInfo _instructionInfoTable[256] = {
        ['+'] = { .kind = INSTRUCTION_ADD, .val.increment = 1 },
        ['-'] = { .kind = INSTRUCTION_ADD, .val.increment = -1 },
        ['>'] = { .kind = INSTRCUTION_SHIFT, .val.increment = 1 },
        ['<'] = { .kind = INSTRCUTION_SHIFT, .val.increment = -1 },
        [','] = { .kind = INSTRUCTION_IN },
        ['.'] = { .kind = INSTRUCTION_OUT },
    };

    return _instructionInfoTable[(uint8_t)c];
}

static void _parseLoop(void)
{
    bool loopSuccess = false;
    InstructionNode *loopRootNode = malloc(sizeof(InstructionNode));
    loopRootNode->info.kind = INSTRUCTION_LOOP;
    if (_lastNode)
    {
        _lastNode->next = loopRootNode;
        _lastNode = loopRootNode;
    }

    char *start = _cursor;
    while (*_cursor != '\0')
    {
        if (*_cursor == '[')
        {
            _cursor++;
            _parseLoop();
            continue;
        } else if (*_cursor == ']'){
            _cursor++;
            loopSuccess = true;
            break;
        }

        InstructionInfo info = _getInfo(*_cursor);
        if (info.kind == 0)
        {
            _cursor++;
            continue;
        }

        _currentNode = malloc(sizeof(InstructionNode));
        _currentNode->info = info;
        if (_lastNode)
            _lastNode->next = _currentNode;

        _lastNode = _currentNode;
        _cursor++;
    }

    loopRootNode->info.val.loopLength = (uintptr_t)_cursor - (uintptr_t)start;
    if (loopSuccess != true)
    {
        ERR_FMT("%s: unmatched [\n", inputFile);
        _success = false;
    }
}

InstructionNode *parse(char *buf)
{
    _success = true;
    _cursor = buf;
    while (*_cursor != '\0')
    {
        if (*_cursor == '[')
        {
            _cursor++;
            _parseLoop();
            continue;
        } else if (*_cursor == ']')
        {
            ERR_FMT("%s: unmatched ]\n", inputFile);
            _success = false;
            _cursor++;
            continue;
        }

        InstructionInfo info = _getInfo(*_cursor);
        if (info.kind == 0)
        {
            _cursor++;
            continue;
        }

        _currentNode = malloc(sizeof(InstructionNode));
        _currentNode->info = info;
        if (!_rootNode)
            _rootNode = _currentNode;
        else
            _lastNode->next = _currentNode;

        _lastNode = _currentNode;
        _cursor++;
    }

    return _success == true ? _rootNode : NULL;
}
