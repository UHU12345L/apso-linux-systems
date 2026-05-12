#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>

void r10(){}  // rutina vacia, solo para despertar el pause

int main(int argc, char *argv[])
{
    int pidA = atoi(argv[1]);
    signal(10, r10);

    pause();
    printf("Segundo Mensaje\n");
    kill(pidA, 12);

    pause();
    printf("Quinto Mensaje\n");
    kill(pidA, 12);

    return 0;
}