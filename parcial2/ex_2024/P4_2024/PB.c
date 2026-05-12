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
int llega10 = 0;
void r10() { llega10 = 1; }
int main()
{
    srand(getpid());

    signal(10, r10);
    struct m1 dato;

    printf("Hola soy B con pid %d\n", getpid());
    if (mkfifo("fifoBC", 0600) == -1)
        perror("B: Error mkfifo");

    key_t nombre = ftok("./Makefile", 45);
    if (nombre == -1)
        perror("B: No se puede ftok");

    int cola1 = msgget(nombre, 0600 | IPC_CREAT);
    if (cola1 == -1)
        perror("No puedo en cola 1");

    int vpidc = fork();
    if (vpidc == 0)
    {
        execl("PC", "PC", NULL);
        perror("Error crear c");
        exit(-1);
    }
    else if (vpidc == -1)
    {
        perror("B: Error fork");
    }

    printf("B: Creando fifo\n");

    int f1 = open("fifoBC", O_WRONLY);
    if (f1 == -1)
        perror("B:Error abriendo fifo");

    int n1 = rand() % 2 + 1;

    if (write(f1, &n1, sizeof(n1)) == -1)
        perror("Error escribir en fifo");

    printf("He escrito %d\n", n1);
    // wait(NULL);

    while (!llega10)
    {
        //DE LA COLA SI SE SALE CON SEÑAL, CON FIFO NO
        if (msgrcv(cola1, &dato, sizeof(dato) - sizeof(long), 1, 0) == -1)
            perror("error rcv B(tiene que pasar)");
        else printf("B: He recibido %d\n", dato.num);
    }

    close(f1);

    kill(getppid(), 12);
    wait(NULL);

    printf("Adios soy B\n");
    unlink("fifoBC");
    msgctl(cola1, IPC_RMID, NULL);
    return 0;
}