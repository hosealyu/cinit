#include <stdio.h>

#include "hello.h"

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;
    puts(hello_message());
    return 0;
}
