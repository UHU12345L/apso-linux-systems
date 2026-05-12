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

int blisto = 0;
void r10()
{
    blisto = 1;
    signal(10, r10);
    write(2, "A recibio señal 10\n", 19);

}
int clisto = 0;
void r12()
{
    clisto = 1;
    signal(12, r12);
     write(2, "A recibio señal 12\n", 19);

}
int seguir = 1;
void r14()
{
    seguir = 0;
}

int main()
{
    signal(10, r10);
    signal(12, r12);

    printf("Soy el proceso A con pid %d \n", getpid());
    struct mitipo mensaje;
    key_t clave = ftok("./Makefile", 45);
    if (clave == (key_t)-1)
        perror("A: error ftok");
    int cola = msgget(clave, 0600 | IPC_CREAT);
    if (cola == -1)
        perror("Error msgget");

    int tubBC[2];
    if (pipe(tubBC) == -1)
        perror("A: errror pipe");
    int vpidb = fork();
    if (vpidb == 0)
    {
        close(tubBC[0]);
        close(1);
        dup(tubBC[1]);
        close(tubBC[1]);
        execl("B", "B", NULL);
        perror("A: error en execl b");
        exit(-1);
    }
    else if (vpidb == -1)
        perror("A: error fork b");

    int vpidc = fork();

    if (vpidc == 0)
    {
        close(1);
        if (open("infoC", O_WRONLY | O_CREAT, 0600) == -1)
            perror("Error open");

        close(tubBC[1]);
        close(0);
        dup(tubBC[0]);
        close(tubBC[0]);
        execl("C", "C", NULL);
        perror("A: error en execl c");
        exit(-1);
    }
    else if (vpidc == -1)
        perror("A: error fork c");

    close(tubBC[0]);
    close(tubBC[1]);
    srand(getpid());
    printf("A: listo\n");

    while (!blisto || !clisto){
        sleep(1);
    }
    printf("blisto=%d clisto=%d\n", blisto, clisto);

    int alarmita = rand() % 6 + 5;
    signal(SIGALRM, r14);
    alarm(alarmita);
    do
    {

        int numero = rand() % 50 + 1;
        mensaje.num = numero;
        mensaje.tipo = 1;
        if (msgsnd(cola, &mensaje, sizeof(mensaje) - sizeof(long), 0) == -1)
            if (seguir)
                perror("A: error enviar");
        sleep(1);
    } while (seguir);
    if (!seguir)
    {
        mensaje.num = 0;
        mensaje.tipo = 1;
        if (msgsnd(cola, &mensaje, sizeof(mensaje) - sizeof(long), 0) == -1)
            perror("A: error enviar");
    }

    int retorno;
    int hijo = wait(&retorno);
    if (hijo != vpidc)
        wait(&retorno);
    int r;
    do
    {
        r = msgrcv(cola, &mensaje, sizeof(mensaje) - sizeof(long), 2, IPC_NOWAIT);
        if (r != -1)
            printf("A: C envio %d\n", mensaje.num);
    } while (r != -1);
    if (WIFEXITED(retorno))
    {
        int valor = WEXITSTATUS(retorno);
        if (valor == 0)
            printf("A: C no proceso nada\n");
        else
            printf("A: C proceso mensajes\n");
    }
    if (msgctl(cola, IPC_RMID, NULL) == -1)
        perror("Error msgctl");
    printf("A: adios!\n");

    return 0;
}