#include <signal.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main(){
    printf("Soy A con pid %d\n", getpid());

    int vpidb=fork();
    if(vpidb==0){
        execl("B","B", NULL);
        perror("Error en execl b");
        exit(-1);
    }else if (vpidb==-1){
        perror("Error en el fork");
    }
    int vpidc=fork();
    if(vpidc==0){
        execl("C","C", NULL);
        perror("Error en execl c");
        exit(-1);
    }else if (vpidc==-1){
        perror("Error en el fork");
    }
    wait(NULL);
    wait(NULL);
    printf("Soy A, adios\n");
    return 0;
}