#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/ipc.h>
#include <sys/msg.h>
struct mitipo1
{
    long tipo;
    int num;
};
int main()
{
    printf("Soy el proceso C con pid %d\n", getpid());
    key_t clave = ftok("./Makefile", 45);
    if (clave == (key_t)-1)
        perror("A: Error en ftok");
    int cola1 = msgget(clave, 0600 | IPC_CREAT);
    if (cola1 == -1)
        perror("C: error en msgget");

    int f = open("fifoBC", O_RDONLY);
    if (f == -1)
        perror("C: error al abrir fifo");
    int pidb;
    if (read(f, &pidb, sizeof(pidb)) == -1)
        perror("C: error al leer fifo");

    printf("El pidb leido es: %d\n", pidb);
    struct mitipo1 info;
    srand(getpid());
    info.tipo = 1;
    info.num = rand() % 100 + 1;
    if (msgsnd(cola1, &info, sizeof(info) - sizeof(long), 0) == -1)
        perror("C: Error al escribir en cola");

    if(close(f)==-1)perror("B: Error cerrar fifo");

    kill(pidb,10);

    printf("Adios, Soy el proceso C\n");
    return 0;
}