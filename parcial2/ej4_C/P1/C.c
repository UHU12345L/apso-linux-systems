#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
int main(){
    srand(getpid());

    printf("Soy C con pid %d\n", getpid());

    int imprimir=rand()%5+6;
    printf("Numero aleatorio C: %d\n", imprimir);
    printf("C: adios\n");
    exit(imprimir);
    return 0;
}