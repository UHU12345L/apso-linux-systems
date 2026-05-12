#include <stdio.h>
#include <signal.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>

int main(){

    printf("Soy el proceso A con pid %d\n", getpid());

    int vpidb=fork();
    if(vpidb==0){
        execl("B","B", NULL);
        perror("Error al crear B");
        exit(-1);
    }else if(vpidb==-1){
        perror("A: error en fork b");
    }

    int vpidc=fork();
    if(vpidc==0){
        execl("C","C", NULL);
        perror("Error al crear C");
        exit(-1);
    }else if(vpidc==-1){
        perror("A: error en fork C");
    }

    wait(NULL);
    wait(NULL);
    printf("A: Adios!\n");
    return 0;
}