#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>  
#include <sys/wait.h> 

int main(){
    printf("Soy el proceso A con pid %d\n", getpid());

    int vpidb=fork();
    if(vpidb==0){
        execl("PB", "PB", NULL);
        perror("Error al crear PB");
        exit(-1);

    }else if(vpidb==-1){
        perror("Error en el fork de PB");
    }

    int vpidc=fork();
    if(vpidc==0){
        execl("PC", "PC", NULL);
        perror("Error al crear PC");
        exit(-1);

    }else if(vpidc==-1){
        perror("Error en el fork de PC");
    }

    wait(NULL);
    wait(NULL);
    printf("Adios, Soy el proceso A\n");

}