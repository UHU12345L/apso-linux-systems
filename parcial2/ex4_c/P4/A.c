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

int bpreparado = 0;
int cpreparado = 0;
void r10() { bpreparado = 1; }
void r12() { cpreparado = 1; }
int seguir = 1;
void r14()
{
    seguir = 0;
}
int main()
{
    signal(10, r10);
    signal(12, r12);
    signal(SIGALRM, r14);
    srand(getpid());
    int segundos = rand() % 11 + 10;

    printf("Soy el proceso A con pid %d\n", getpid());
    struct mitipo1 info;

    int crearB = mkfifo("fifo_b", 0777);
    if (crearB == -1)
        perror("A: error al crear fifo_b");

    int crearC = mkfifo("fifo_c", 0777);
    if (crearC == -1)
        perror("A: error al crear fifo_c");

    key_t clave = ftok("./Makefile", 45);
    if (clave == -1)
        perror("Error en ftok");
    int cola = msgget(clave, 0600 | IPC_CREAT);
    if (cola == -1)
        perror("A: error en msgget");

    int vpidb = fork();
    if (vpidb == 0)
    {
        execl("B", "B", NULL);
        perror("Error en execl b");
        exit(-1);
    }
    else if (vpidb == -1)
    {
        perror("Error en el fork b");
    }
    int vpidc = fork();
    if (vpidc == 0)
    {
        execl("C", "C", NULL);
        perror("Error en execl c");
        exit(-1);
    }
    else if (vpidc == -1)
    {
        perror("Error en el fork c");
    }

    int f1 = open("fifo_b", O_WRONLY);
    if (f1 == -1)
        perror("A: error al abrir fifo_b");
    if (write(f1, &vpidc, sizeof(vpidc)) == -1)
        perror("A: error en write fifo_b");
    int f2 = open("fifo_c", O_WRONLY);
    if (f2 == -1)
        perror("A: error al abrir fifo_c");
    if (write(f2, &vpidb, sizeof(vpidb)) == -1)
        perror("A: error en write fifo_b");

    int numero;
    printf("A preparado\n");
    while (!bpreparado || !cpreparado)
        pause();
    if (bpreparado && cpreparado)
    {
        alarm(segundos);

        do
        {
            scanf("%d", &numero);
            if (numero % 2 == 0)
            {
                if (write(f1, &numero, sizeof(numero)) == -1)
                    perror("A: error write fifo_b");
            }
            else
            {
                if (write(f2, &numero, sizeof(numero)) == -1)
                    perror("A: error write fifo_c");
            }

            if (msgrcv(cola, &info, sizeof(info) - sizeof(long), 0, 0) == -1)
            {
                perror("A: Error al leer en cola");
            }
            else
            {
                if (info.tipo == 1)
                    printf("B envia: %d\n", info.num);
                else
                    printf("C envia: %d\n", info.num);
            }

           
        } while (numero != 0 && seguir);
    }

    if (close(f1) == -1)
        perror("A: Error cerrar fifo");
    if (close(f2) == -1)
        perror("A: Error cerrar fifo");

    wait(NULL);
    wait(NULL);
    if (unlink("fifo_b") == -1)
        perror("A: error unlink fifo_b");
    if (unlink("fifo_c") == -1)
        perror("A: error unlink fifo_c");
    if (msgctl(cola, IPC_RMID, NULL) == -1)
        perror("A: error msgctl");
    printf("A: adios!\n");
    return 0;
}