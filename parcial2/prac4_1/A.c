#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>

void r12(){} //despertar pause

int main()
{
    //B y C mandan señal 12
    signal(12, r12);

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

    int vpidc = fork();
    if(vpidc == 0){
        execl("C", "C", pidA_str, NULL);
        perror("Error al crear C");
        exit(-1);
    }
    else if(vpidc == -1)
        perror("Error del fork C");

    sleep(1); //dar tiempo a B y C a llegar a pause
    printf("Primer Mensaje\n");

    kill(vpidb, 10); //avisar a B para segundo
    pause();

    kill(vpidc, 10); //avisar a C para los suyos
    pause();

    kill(vpidb, 10); //avisar a B para Quinto
    pause();

    printf("Ultimo Mensaje\n");

    return 0;
}