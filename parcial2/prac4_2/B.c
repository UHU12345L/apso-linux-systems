#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>

int resultado = 0; // por defecto, gana la alarma
void r10(){ resultado = 1; } // llega señal de A, gana A
void r11(){ resultado = 2; } // llega señal de C, gana C
void r14(){ resultado = 0; } // llega alarma, juego abortado

int main(int argc, char *argv[])
{
    int pidA = atoi(argv[1]);
    signal(10, r10);
    signal(14, r14);
    signal(11, r11); 
    printf("Bienvenido soy el proceso B\n");

    char pidB_str[10];
    snprintf(pidB_str, 10, "%d", getpid());

    int vpidc = fork();
    if(vpidc == 0){
        execl("C", "C", pidB_str, NULL);
        perror("Error al crear C");
        exit(-1);
    }
    else if(vpidc == -1)
        perror("Error del fork C");


    
    sleep(1);

    kill(pidA, 12);

    kill(vpidc, 10);

    srand(getpid());
    int numero = rand() % 4 + 3;
    printf("Numero aleatorio: %d \n", numero);

    signal(SIGALRM, r14);
    alarm(numero);

    pause(); // espera la primera senal que llegue
    exit(resultado);
    return 0;
}