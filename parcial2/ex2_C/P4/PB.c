#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <signal.h>

int recibido10=0;
void r10(){recibido10=1;}

struct mitipo1
{
    long tipo;
    int num;
};

int main()
{
    signal(10,r10);

    printf("Soy el proceso B con pid %d\n", getpid());
    key_t clave = ftok("./Makefile", 45);
    if (clave == (key_t)-1)
        perror("A: Error en ftok");
    int cola1 = msgget(clave, 0600 | IPC_CREAT);
    if (cola1 == -1)
        perror("B: error en msgget");

    int f = open("fifoBC", O_WRONLY);
    if (f == -1)
        perror("B: error al abrir fifo");

    int pidb = getpid();
    if (write(f, &pidb, sizeof(pidb)) == -1)
        perror("B: error al escribir en fifo");

    struct mitipo1 info;

    int numMensajes=0;
    while(recibido10==0){
    if (msgrcv(cola1, &info, sizeof(info) - sizeof(long), 1, 0) == -1)
    {
        perror("B: error msgrcv");
    }
    else
    {
        printf("B: numero leido: %d\n", info.num);
        numMensajes++;
    }

    }

    if(close(f)==-1)perror("B: Error cerrar fifo");
    printf("Adios, Soy el proceso B\n");

    if(recibido10==1){
        kill(getppid(),12);
        if(numMensajes==0){
            exit(0);
        }else{
            exit(1);
        }
    }
    return 0;
}