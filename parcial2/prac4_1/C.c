#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>

int seguir = 1;
void r10(){}
void r14(){ seguir = 0; }  // cuando llega alarma para el bucle

int main(int argc, char *argv[])
{
    int pidA = atoi(argv[1]);
    signal(10, r10);
    signal(SIGALRM, r14);

    pause();
    printf("Tercer Mensaje\n");

    alarm(4);
    while(seguir){
        sleep(1);
        if(seguir)
            printf("Esperando Alarma....\n");
    }

    printf("Cuarto Mensaje\n");
    kill(pidA, 12);

    return 0;
}