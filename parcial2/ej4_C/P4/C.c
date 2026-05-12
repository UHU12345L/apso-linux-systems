#include <signal.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>

int llega22 = 0;
void r22(){ llega22 = 1; }

int main(){
    signal(22, r22);

    while(!llega22) pause(); // espera señal de A

    printf("Tercer mensaje (C)\n");
    kill(getppid(), 23); // avisa a A

    printf("C: adios\n");
    return 0;
}