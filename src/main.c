#include "bfc.h"

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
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

int main(int argc, char **argv)
{
    (void)argc;
    program = argv[0];
    inputFile = argv[1];
    inputFd = open(inputFile, O_RDONLY);
    if (inputFd == -1)
    {
        error(0, errno, "%s", inputFile);
        return EXIT_FAILURE;
    }

    fstat(inputFd, &inputStatBuf);
    inputBuf = malloc(inputStatBuf.st_size + 1);
    if (!inputBuf)
    {
        error(0, errno, "allocation error");
        return EXIT_FAILURE;
    }

    (void)read(inputFd, inputBuf, inputStatBuf.st_size);
    inputBuf[inputStatBuf.st_size] = '\0';
    close(inputFd);
    InstructionNode *rootNode = parse(inputBuf);
    (void)rootNode;
    return EXIT_SUCCESS;
}
