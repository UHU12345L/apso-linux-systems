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
    printf("Soy el proceso B con pid %d \n", getpid());

    printf("B: listo\n");
    kill(getppid(),10);

    struct mitipo mensaje;
    key_t clave = ftok("./Makefile", 45);
    if (clave == (key_t)-1)
        perror("A: error ftok");
    int cola = msgget(clave, 0600 | IPC_CREAT);
    if (cola == -1)
        perror("Error msgget");

    for (int i = 0; i < 5; i++)
    {
        if (msgrcv(cola, &mensaje, sizeof(mensaje) - sizeof(long), 1, 0) == -1)
            perror("B: error leer");
        int escribir = mensaje.num * 2;
        if(write(1, &escribir, sizeof(escribir))==-1)perror("B: error en write");
    }

    printf("B: adios!\n");

    return 0;
}