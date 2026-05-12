#include <signal.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>

int llega10 = 0;
void r10(){ llega10 = 1; }

int main(){
    signal(10, r10);

    // espera primera señal de A
    while(!llega10) pause();
    llega10 = 0; // reinicia para la segunda vez

    printf("Segundo mensaje (B)\n");
    kill(getppid(), 12); // avisa a A

    // espera segunda señal de A
    while(!llega10) pause();

    printf("Cuarto mensaje (B)\n");
    kill(getppid(), 16); // avisa a A con señal distinta

    printf("B: adios\n");
    return 0;
}