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
void r15(){recibido=1;}
int main()
{
    signal(15,r15);

    printf("Soy el proceso C con pid %d\n", getpid());
    sleep(3);
    struct mtipo1 info;
    srand(getpid());

    key_t clave = ftok("./Makefile", 45);
    if (clave == (key_t)-1)
        perror("A: Error ftok al crear cola");

    
    int fr = open("fifoPIDs", O_RDONLY);
    if (fr == -1)
        perror("C: error abrir fifo lectura");
    int pidb;
    if (read(fr, &pidb, sizeof(pidb)) == -1)
        perror("C: error read fifo");
    if (close(fr) == -1)
        perror("C: error close fifo lectura");

    int cola1 = msgget(clave, 0600 | IPC_CREAT);
    if (cola1 == -1)
        perror("C: error msgget");

    struct mtipo1 leido;
    if (msgrcv(cola1, &leido, sizeof(leido) - sizeof(long), 1, 0) == -1)
        perror("C: error al recibir de cola");
    printf("Mensaje recibido: %d\n", leido.num);

    info.tipo = 2;
    int numAleatorio = -(rand() % 50 + 1);
    info.num = numAleatorio;
    if (msgsnd(cola1, &info, sizeof(info) - sizeof(long), 0) == -1)
    {
        perror("C: Error al enviar numero");
    }
    int matar=kill(getppid(),12);
    if(matar==-1) perror("C; Error en el kill");
    printf("C: Adios!\n");
    exit(0);
    return 0;
}