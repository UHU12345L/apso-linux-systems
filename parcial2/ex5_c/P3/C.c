#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <sys/ipc.h>
#include <fcntl.h>
#include <sys/msg.h>
#include <signal.h>
struct mitipo
{
    long tipo;
    int num;
};
int main()
{
    printf("Soy el proceso C con pid %d \n", getpid());

    printf("C: listo\n");
    kill(getppid(),12);


    struct mitipo mensaje;
    key_t clave = ftok("./Makefile", 45);
    if (clave == (key_t)-1)
        perror("A: error ftok");
    int cola = msgget(clave, 0600 | IPC_CREAT);
    if (cola == -1)
        perror("Error msgget");

    int procesados = 0;
    for (int i = 0; i < 5; i++)
    {
        int dato;
        if(read(0, &dato, sizeof(dato))==-1) perror("C:error read");
        mensaje.num = dato * 3;
        mensaje.tipo = 2;
        if (msgsnd(cola, &mensaje, sizeof(mensaje) - sizeof(long), 0) == -1)
            perror("A: error enviar");
        procesados++;
    }
    printf("C: adios!\n");

    if (procesados == 0)
    {
        exit(0);
    }
    else
    {
        exit(1);
    }

    return 0;
}