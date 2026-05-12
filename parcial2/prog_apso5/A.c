#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <fcntl.h>

int main(){
    printf("Soy el proceso A con pid%d\n", getpid());

    int vpidb=fork();
    if(vpidb==0){
        execl("B","B",NULL); //1er argumento ruta, 2º argumento nombre
        perror("Error al crear B");
        exit(-1);
    }
    else if(vpidb==-1)
        perror("Error del fork");


    int vpidc=fork();
    if(vpidc==0){
        execl("C","C",NULL);
        perror("Error al crear C");
        exit(-1);
    }
    else if(vpidc==-1)
        perror("Error del fork");


    printf("A: hijos creados\n");
    printf("A: pid de B: %d pid de C %d\n", vpidb,vpidc);
    printf("A: fin de proceso\n");
    wait(NULL);
    wait(NULL);

    return 0;

}   
