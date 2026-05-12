#include <stdio.h>
#include <signal.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/ipc.h>
#include <sys/msg.h>
struct mtipo1
{
    long tipo;
    int num;
};
int recibido=0;

void r12(){recibido=1;}
int main()
{

    signal(12,r12);
    printf("Soy el proceso A con pid %d\n", getpid());
    struct mtipo1 info;

    if (mkfifo("fifoPIDs", 0777) == -1)
        perror("A: error crear fifoPIDs");

    key_t clave = ftok("./Makefile", 45);
    if (clave == (key_t)-1)
        perror("A: Error ftok al crear cola");

    int cola1 = msgget(clave, 0600 | IPC_CREAT);
    if (cola1 == -1)
        perror("A: error msgget");

    int vpidb = fork();
    if (vpidb == 0)
    {
        execl("B", "B", NULL);
        perror("Error al crear B");
        exit(-1);
    }
    else if (vpidb == -1)
    {
        perror("A: error en fork b");
    }

    int vpidc = fork();
    if (vpidc == 0)
    {
        execl("C", "C", NULL);
        perror("Error al crear C");
        exit(-1);
    }
    else if (vpidc == -1)
    {
        perror("A: error en fork C");
    }

    if (msgrcv(cola1, &info, sizeof(info) - sizeof(long), 2, 0) == -1)
        perror("A: error al recibir de cola");
    printf("Mensaje recibido: %d\n", info.num);

        if(recibido){
        printf("A: Comunicacion finalizada\n");
    }
    
    wait(NULL);
    wait(NULL);
    unlink("fifoPIDs");
    msgctl(cola1, IPC_RMID, NULL);
    pause();

    printf("A: Adios!\n");
    return 0;
}