#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <sys/stat.h>

int main()
{
    printf("Soy el proceso A con pid %d\n", getpid());

    mkfifo("fifo1", 0600);

    int vpidb = fork();
    if (vpidb == 0)
    {
        execl("B", "B", NULL);
        perror("Error al crear B");
        exit(-1);
    }
    else if (vpidb == -1)
        perror("Error del fork");

    int vpidc = fork();
    if (vpidc == 0)
    {
        execl("C", "C", NULL);
        perror("Error al crear C");
        exit(-1);
    }
    else if (vpidc == -1)
        perror("Error del fork");

    printf("a: hijos creados\n");

    wait(NULL);
    wait(NULL);
    printf("a: fin de A\n");

    if(unlink("fifo1")==-1) perror("Error al borrar la fifo");
    
    return 0;
}