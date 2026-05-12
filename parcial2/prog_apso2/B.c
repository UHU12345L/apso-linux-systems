#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
int main(){
    srand(getpid()); 
    
    printf("Soy el proceso B, con pid %d\n", getpid());

    int dormido= rand()%4+2;
    sleep(10);//tengo que dividir o sacar modulo porq pid puede ser muy grande

    printf("Fin de B\n");

    return dormido;
}