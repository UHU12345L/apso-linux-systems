#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <stdlib.h>
#include <signal.h>
struct m1
{
    long tipo;
    int num;
};

int main()
{
    struct m1 dato;
    printf("Hola soy C con pid %d\n", getpid());
    key_t nombre = ftok("./Makefile", 45);

    int cola1 = msgget(nombre, 0600 | IPC_CREAT);
    if (cola1 == -1)
        perror("No puedo en cola 1");

    if (nombre == -1)
        perror("B: No se puede ftok");
    sleep(2);

    int f1 = open("fifoBC", O_RDONLY);
    if (f1 == -1)
    {
        perror("B:Error abriendo fifo");
        exit(-1);
    }

    int pida;

    if (read(f1, &pida, sizeof(pida)) == -1)
        perror("Error leer en fifo");

    printf("He leido y ahora escribo en cola\n");

    dato.tipo = 1;

    srand(getpid());
    dato.num = rand() % 100 + 100;
    if (msgsnd(cola1, &dato, sizeof(dato) - sizeof(long), 0) == -1)
        perror("error enviar c");

    printf("C: envio %d\n", dato.num);
    printf("Adios soy C\n");
    kill(getppid(), 10);

    return 0;
}