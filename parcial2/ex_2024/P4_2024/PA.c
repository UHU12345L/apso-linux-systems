#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <stdlib.h>
#include <signal.h>

int llega12 = 0;
void r12() { llega12 = 1; }
int main()
{
    signal(12, r12);

    printf("Hola soy A con pid %d\n", getpid());

    int vpidb = fork();
    if (vpidb == 0)
    {
        execl("PB", "PB", NULL);
        perror("Error crear b");
        exit(-1);
    }
    else if (vpidb == -1)
    {
        perror("A: Error fork");
    }

    if (!llega12)
    {
        pause();
    }
    if (llega12)
    {
        printf("A: comunicacion terminada\n");
    }
    wait(NULL);
    printf("Adios soy A\n");

    return 0;
}