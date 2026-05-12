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
int main()
{
    printf("Hola soy B con pid %d\n", getpid());
     printf("B:listo\n");
    sleep(1);
     kill(getppid(),10);
     key_t clave = ftok("./Makefile", 45);
    if (clave == (key_t)-1)
        perror("A: error ftok");
    int cola = msgget(clave, 0600 | IPC_CREAT);
    if (cola == -1)
        perror("A: Error msgget");
    struct mitipo1 info;
    int pantalla = dup(2);
    close(2);
    if(open("/dev/tty", O_WRONLY)==-1) perror("B: error open tty");
    int f = open("fifoAB", O_RDONLY);
    if (f == -1)
        perror("A: Error open");

    int intervalo;
    if(read(f, &intervalo, sizeof(intervalo))==-1)perror("B: error read");
    srand(getpid());
    for (int i = 0; i < 5; i++)
    {
        sleep(intervalo);
        info.num=rand() % 100 + 1;
        info.tipo=1;
        if (msgsnd(cola, &info, sizeof(info) - sizeof(long), 0) == -1)
            perror("B: error enviar");
    
        char escribir[50];
        int len=snprintf(escribir, 50,"B: envio %d\n", info.num);
        write(2, escribir, len);
    }

    if(close(f)==-1) perror("B: error close fifo");
    printf("B: adios!\n");

    return 0;
}