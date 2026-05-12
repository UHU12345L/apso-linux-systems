#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
int main(){
    printf("Soy B con pid %d\n", getpid());
    srand(getpid());

    int imprimir=rand()%5+1;
    printf("Numero aleatorio B: %d\n", imprimir);
    printf("B: adios\n");

    exit(imprimir);
    return 0;
}