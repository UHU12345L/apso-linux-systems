#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/wait.h> 

// a: bienvenida
//a:crea b
//b: bienvenida
//b: crea c
//b: espera 1s y manda señal a a
//a: continua generando numero aleatorio
//a: sleep
//a: señal a b
//b: señal a c para que comience
//b: numero aleatorio y alarma
//b: espera señal de a/c/alarma
//b: finaaliza con valores
//a: cdo finaliza b y mensajes
//c: espera a señal de b
//c: numero aleatorio y sleep
//c: envia señal a b
void r12(){} //despertar pause

int main()
{
    //B y C mandan señal 12
    signal(12, r12);
    printf("Bienvenido soy el proceso A\n");

    char pidA_str[10];
    snprintf(pidA_str, 10, "%d", getpid());

    int vpidb = fork();
    if(vpidb == 0){
        execl("B", "B", pidA_str, NULL);
        perror("Error al crear B");
        exit(-1);
    }
    else if(vpidb == -1)
        perror("Error del fork B");

    
    sleep(1); //dar tiempo a B 

    kill(vpidb, 10); //avisar a B para segundo
    pause();


    srand(getpid());
    int numero = rand() % 4 + 2;
    printf("Numero aleatorio: %d \n", numero);
    sleep(numero);
    kill(vpidb,10);
    int retorno;
    wait(&retorno);
    int resultado = WEXITSTATUS(retorno);
    if(resultado == 0) printf("Juego abortado\n");
    else if(resultado == 1) printf("Gano Yo\n");
    else if(resultado == 2) printf("Gana C\n");
    return 0;
}