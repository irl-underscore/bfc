#include "bfc.h"

#include <bits/getopt_core.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <error.h>
#include <errno.h>

const char *program;

const char *inputFile;
int inputFd;
char *inputBuf;
struct stat inputStatBuf;

static void printUsage(void)
{
    printf("Usssaaageee!\n");
}

int main(int argc, char **argv)
{
    static const struct option longOptions[] = {
        {"optimize", required_argument, NULL, 'O'},
        {"output", required_argument, NULL, 'o'},
        {NULL, 0, NULL, 0}
    };

    while (true)
    {
        char c = getopt_long(argc, argv, "O:o:", longOptions, NULL);
        if (c == -1)
            break;

        switch (c) {
            case 'O':
                break;
            case 'o':
                break;
            default:
                printUsage();
                exit(EXIT_FAILURE);
        }
    }

    inputFile = argv[optind];
    if (!inputFile)
    {
        printUsage();
        exit(EXIT_FAILURE);
    }

    inputFd = open(inputFile, O_RDONLY);
    if (inputFd == -1)
    {
        error(0, errno, "%s", inputFile);
        exit(EXIT_FAILURE);
    }

    if (fstat(inputFd, &inputStatBuf) == -1)
    {
        error(0, errno, "%s", inputFile);
        exit(EXIT_FAILURE);
    }

    inputBuf = malloc(inputStatBuf.st_size + 1);
    if (!inputBuf)
    {
        error(0, errno, "allocation error");
        exit(EXIT_FAILURE);
    }

    (void)read(inputFd, inputBuf, inputStatBuf.st_size);
    inputBuf[inputStatBuf.st_size] = '\0';
    close(inputFd);
    InstructionNode *rootNode = parse(inputBuf);
    (void)rootNode;
    exit(EXIT_SUCCESS);
}
