#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>
#include <fcntl.h>

void r10(){}  // rutina vacia, solo para despertar el pause A
void r11(){}  // rutina vacia, solo para despertar el pause C

int main(int argc, char *argv[])
{
    int pidA = atoi(argv[1]);
    signal(10, r10);
    signal(11, r10);

    int f= open("FIFOBC", O_WRONLY);


    int pidb=getpid();
    write(f,&pidb,sizeof(pidb));
    close(f);

    int tubo_lectura=atoi(argv[2]);
    int pidc;
    read(tubo_lectura,&pidc, sizeof(pidc));
    close(tubo_lectura);

    pause();
    printf("Segundo Mensaje\n");
    kill(pidA, 12);
    kill(pidc, 12);
    pause();
    printf("Quinto Mensaje\n");
    kill(pidA, 15);
    return 0;
}