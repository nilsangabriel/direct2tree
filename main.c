#include <stdlib.h>

#include "direct2tree.h"

int main(int argc, char* argv[])
{
    char* path = argc < 2 ? "." : argv[1];
    walk_dir(path);

    return EXIT_SUCCESS;
}