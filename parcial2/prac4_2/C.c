#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>

void r10(){}

int main(int argc, char *argv[])
{
    signal(10, r10);
    pause();
    srand(getpid());
    int numero = rand() % 4 + 2;
    printf("Numero aleatorio: %d \n", numero);
    sleep(numero);

    kill(getppid(), 11);
    return 0;
}