#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <pthread.h>
#include <sys/ipc.h>
#include <sys/msg.h>

int llega14 = 0;
void R14()
{
    llega14 = 1;
}

struct mens
{
    long tipo;
    int num;
};

int main()
{
    struct mens mensaje;
    int num;

    signal(14, R14);
    printf("\t\tPC: mi pid es %d\n", getpid());

    int lafifo = open("fifoBC", O_RDONLY);
        if(lafifo==-1) perror("Error C: abrir fifo");

    if(read(lafifo, &num, sizeof(num))<=0) perror("Error C: leer fifo");
    printf("\t\tPC: Intervalo de envío: %d\n",num);


    key_t nombre = ftok("./Makefile", 23);
    if (nombre == -1)
        perror("ftot");
    int cola = msgget(nombre, 0600 | IPC_CREAT);
    if (cola == -1)
        perror("msgget");

    alarm(5);
    mensaje.tipo=1;
    while (!llega14)
    {
        mensaje.num=rand()%100+100;
        msgsnd(cola, &mensaje, sizeof(mensaje) - sizeof(long), 0);
        sleep(num);
    }
    kill(getppid(), 10);
    close(lafifo);

    printf("\t\tPC: Fin\n");

    return 0;
}

