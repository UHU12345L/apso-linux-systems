#include <stdio.h>
#include <signal.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <unistd.h>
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
int blisto=0;
int clisto=0;
void r10(){
 blisto=1;

}
void r12(){
 clisto=1;

}
int main()
{
    signal(12,r12);
    signal(10,r10);
    printf("Hola soy A con pid %d\n", getpid());
    if (mkfifo("fifoAB", 0777) == -1)
        perror("A: error mkfifo");

    key_t clave = ftok("./Makefile", 45);
    if (clave == (key_t)-1)
        perror("A: error ftok");
    int cola = msgget(clave, 0600 | IPC_CREAT);
    if (cola == -1)
        perror("A: Error msgget");
    struct mitipo1 info;

    int vpidb = fork();
    if (vpidb == 0)
    {
        close(1);
        open("infoB",O_WRONLY|O_CREAT,0600);
        execl("B", "B", NULL);
        perror("Error en execl B");
        exit(-1);
    }
    else if (vpidb == -1)
    {
        perror("Error en el fork B");
    }
    printf("A: he creado a b\n");

    int vpidc = fork();
    if (vpidc == 0)
    {
        execl("C", "C", NULL);
        perror("Error en execl C");
        exit(-1);
    }
    else if (vpidc == -1)
    {
        perror("Error en el fork C");
    }

    printf("A: he creado a c\n");

    int f = open("fifoAB", O_WRONLY);
    if (f == -1)
        perror("A: Error open");

    srand(getpid());

    printf("A:listo\n");
    while(!blisto || !clisto) pause();

    int escribir = rand() % 5 + 1;
    write(f, &escribir, sizeof(escribir));

    for (int i = 0; i < 5; i++)
    {
        if (msgrcv(cola, &info, sizeof(info) - sizeof(long), 2, 0) == -1)
            perror("A: error recibir");
        printf("A: C envio %d\n", info.num);
    }
    int retorno;
    int hijo =wait(&retorno);
    if(hijo != vpidc) wait(&retorno);

    if (WIFEXITED(retorno))
    {
        int valor = WEXITSTATUS(retorno);
        if (valor == 0)
            printf("A: C no envio  nada\n");
        else
            printf("A: C envio mensajes\n");
    }

    if (close(f) == -1)
        perror("A: error close");
    if (unlink("fifoAB") == -1)
        perror("Error unlink");
    if(msgctl(cola, IPC_RMID, NULL)==-1) perror("A: error msgctl");
        printf("A: adios!\n");

    return 0;
}