#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>
#include <fcntl.h>

int seguir = 1;
void r10(){}
void r14(){ seguir = 0; }  // cuando llega alarma para el bucle

int main(int argc, char *argv[])
{
    signal(12, r10);
    signal(SIGALRM, r14);

    int f= open("FIFOBC", O_RDONLY);
    int pidb;
    read(f,&pidb,sizeof(pidb));
    close(f);
    signal(10,r10);
    pause();
    printf("Tercer Mensaje\n");

    alarm(3);
    while(seguir){
        sleep(1);
        if(seguir)
            printf("Esperando Alarma....\n");
    }

    printf("Cuarto Mensaje\n");
    kill(pidb, 11);

    return 0;
}