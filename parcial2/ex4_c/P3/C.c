#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <fcntl.h>
#include <signal.h>

struct mitipo1
{
    long tipo;
    int num;
};
int main()
{
    printf("Soy el proceso C con pid %d\n", getpid());
    struct mitipo1 info;
    key_t clave = ftok("./Makefile", 45);
    if (clave == -1)
        perror("Error en ftok");
    int cola = msgget(clave, 0600 | IPC_CREAT);
    if (cola == -1)
        perror("A: error en msgget");

    int f1 = open("fifo_c", O_RDONLY);
    if (f1 == -1)
        perror("C: error al abrir fifo_c");

    int vpidb;
    if (read(f1, &vpidb, sizeof(vpidb)) == -1)
        perror("C: Error read pid");

    int numero;
    printf("C preparado\n");
    kill(getppid(),12);

    do
    {
        if (read(f1, &numero, sizeof(numero)) == -1)
            perror("C: Error read numero");
        if (numero != 0)
        {
            info.tipo = 2;
            info.num = numero * 5;
            if (msgsnd(cola, &info, sizeof(info) - sizeof(long), 0) == -1)
                perror("B: Error al escribir en cola");
        }

    } while (numero != 0);

    if (close(f1) == -1)
        perror("C:  error close fifo");

    printf("C: adios!\n");
    return 0;
}