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
    sleep(1);
    printf("B: listo\n");
    write(2, "B va a hacer kill\n", 18); // escribir en canal 2 (errores) que no está redireccionado
    kill(getppid(), 10);

    struct mitipo mensaje;
    key_t clave = ftok("./Makefile", 45);
    if (clave == (key_t)-1)
        perror("A: error ftok");
    int cola = msgget(clave, 0600 | IPC_CREAT);
    if (cola == -1)
        perror("Error msgget");

    int num;
    do
    {
        if (msgrcv(cola, &mensaje, sizeof(mensaje) - sizeof(long), 1, 0) == -1)
            perror("B: error leer");
        if (mensaje.num != 0)
        {
            int escribir = mensaje.num * 2;
            if (write(1, &escribir, sizeof(escribir)) == -1)
                perror("B: error write");
        }
        else
        {
            // escribe 0 en PIPE para avisar a C
            int cero = 0;
            if (write(1, &cero, sizeof(cero)) == -1)
                perror("B: error write cero");
        }
    } while (mensaje.num != 0);

    printf("B: adios!\n");

    return 0;
}