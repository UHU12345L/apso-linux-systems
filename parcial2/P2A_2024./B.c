#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/ipc.h>
#include <sys/msg.h>

int llega10 = 0;
void R10()
{
    llega10 = 1;
}

struct mens
{
    long tipo;
    int num;
};

int main()
{
    struct mens mensaje;

    signal(10, R10);
    srand(getpid());

    key_t nombre = ftok("./Makefile", 23);
    if (nombre == -1)
        perror("ftot");
    int cola = msgget(nombre, 0600 | IPC_CREAT);
    if (cola == -1)
        perror("msgget");

    printf("\tPB: mi pid es %d\n", getpid());

    // Lanza el proceso C
    int pidC = fork();
    if (pidC == 0)
    {
        // close(1);
        // open("fichC",O_WRONLY|O_CREAT|O_TRUNC,0666);
        execl("C", "C", NULL);
        perror("Error de execl");
        exit(-1);
    }
    else if (pidC == -1)
        perror("Error de fork para C");

    int lafifo = open("fifoBC", O_WRONLY);
    if (lafifo == -1)
        perror("Error B: abrir fifo");
    int num = rand() % 2 + 1;
    if (write(lafifo, &num, sizeof(num)) == -1)
        perror("Error B: escribir fifo");

    while (!llega10)
    {
        if (msgrcv(cola, &mensaje, sizeof(mensaje) - sizeof(long), 0, 0) != -1)
            printf("\tPB: numero leido %d\n", mensaje.num);
    }

    kill(getppid(), 12);
    close(lafifo);
    wait(NULL);

    if (msgctl(cola, IPC_RMID, NULL) == -1)
        perror("Error B: borrar cola");

    printf("\tPB: Fin\n");

    return 0;
}

