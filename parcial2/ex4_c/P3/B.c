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
    printf("Soy el proceso B con pid %d\n", getpid());
    struct mitipo1 info;
    key_t clave = ftok("./Makefile", 45);
    if (clave == -1)
        perror("Error en ftok");
    int cola = msgget(clave, 0600 | IPC_CREAT);
    if (cola == -1)
        perror("A: error en msgget");

    int f1 = open("fifo_b", O_RDONLY);
    if (f1 == -1)
        perror("B: error al abrir fifo_b");
    int vpidc;
    if (read(f1, &vpidc, sizeof(vpidc)) == -1)
        perror("B: Error read pid");

    int numero;
    printf("B preparado\n");
    kill(getppid(),10);
    do
    {
        if (read(f1, &numero, sizeof(numero)) == -1)
            perror("B: Error read numero");
        if (numero != 0)
        {
            info.tipo = 1;
            info.num = numero * 5;
            if (msgsnd(cola, &info, sizeof(info) - sizeof(long), 0) == -1)
                perror("B: Error al escribir en cola");
        }

    } while (numero != 0);

    if (close(f1) == -1)
        perror("B: error close fifo");
    printf("B: adios!\n");
    return 0;
}