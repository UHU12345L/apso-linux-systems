#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>
void R10(){
    printf("Ha llegado la señal 10\n");
}

int llega14;

void R14(){
    printf("Ha llegado la señal 14\n");
    llega14=1; //true
}

int main(){
    struct sigaction s10;
    s10.sa_flags=0;
    s10.sa_handler=R10;

    signal(10, R10);
    sigaction(10,&s10,NULL);

    signal(14,R14);
    alarm(3); //a partir de ahora en 3s me llega la señal 14

    printf("Hola soy el proceso %d\n", getpid());

    int contador=0;
    while (!llega14){ //mientras cierto
        printf("Haciendo cosas\n");
        contador++;
    }
    printf("cuantos: %d\n",contador);
    return 0;
}