#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <signal.h>

int recibido12 = 0;
void r12() { recibido12 = 1; }
int main()
{
    signal(12, r12);
    printf("Soy el proceso A con pid %d\n", getpid());

    if (mkfifo("fifoBC", 0777) == -1)
    {
        perror("A: Error creando fifoBC");
    }
    key_t clave = ftok("./Makefile", 45);
    if (clave == (key_t)-1)
        perror("A: Error en ftok");
    int cola1 = msgget(clave, 0600 | IPC_CREAT);
    if (cola1 == -1)
        perror("A: error en msgget");

    int vpidb = fork();
    if (vpidb == 0)
    {
        execl("PB", "PB", NULL);
        perror("Error al crear PB");
        exit(-1);
    }
    else if (vpidb == -1)
    {
        perror("Error en el fork de PB");
    }

    int vpidc = fork();
    if (vpidc == 0)
    {
        close(1);
        if (open("infoC", O_WRONLY | O_CREAT, 0600) == -1)
            perror("A: error abrir infoC");
        execl("PC", "PC", NULL);
        perror("Error al crear PC");
        exit(-1);
    }
    else if (vpidc == -1)
    {
        perror("Error en el fork de PC");
    }

    if (!recibido12)
        pause();
    printf("PA: Comunicacion finalizada\n");

    
    wait(NULL);
    int retorno;
    int hijo=wait(&retorno);
    if(hijo!=vpidb){
        wait(&retorno);
    }
    

    if (WIFEXITED(retorno))
    {
        int valor = WEXITSTATUS(retorno);
        if (valor == 0)
        {
            printf("PA: PB no recibio ningun mensaje\n");
        }
        else if (valor == 1)
        {
            printf("PA: PB  recibio mensajes\n");
        }
    }

    if (msgctl(cola1, IPC_RMID, NULL) == -1)
        perror("A: erorr msgctl");
    if (unlink("fifoBC") == -1)
        perror("A: error unlink");
    printf("Adios, Soy el proceso A\n");

    return 0;
}