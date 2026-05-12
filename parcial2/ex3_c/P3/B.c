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

    printf("Soy el proceso B con pid %d\n", getpid());
    sleep(3);
    struct mtipo1 info;

    key_t clave = ftok("./Makefile", 45);
    if (clave == (key_t)-1)
        perror("A: Error ftok al crear cola");

    int cola1 = msgget(clave, 0600 | IPC_CREAT);
    if (cola1 == -1)
        perror("B: error msgget");

    int f = open("fifoPIDs", O_WRONLY);
    if (f == -1)
        perror("B: error al abrir fifo escribir");
    int pidb = getpid();
    if (write(f, &pidb, sizeof(pidb)) == -1)
        perror("B:Error en el write");

    info.tipo = 1;
    srand(getpid());
    info.num = rand() % 50 + 1;
    if (msgsnd(cola1, &info, sizeof(info) - sizeof(long), 0) == -1)
    {
        perror("B: Error al enviar numero");
    }
    if (close(f) == -1)
        perror("B: error cole fifo");
    
    pause();
    if(recibido){
        printf("B: Adios!\n");
    }
    return 0;
}