#include <signal.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>
int main(){
    printf("Soy A con pid %d\n", getpid());

    int vpidb=fork();
    if(vpidb==0){
        execl("B","B", NULL);
        perror("Error execl");
        exit(-1);

    }else if(vpidb==-1){
        perror("Error en fork");
    }

    int vpidc=fork();
    if(vpidc==0){
        execl("C","C", NULL);
        perror("Error execl");
        exit(-1);

    }else if(vpidc==-1){
        perror("Error en fork");
    }
    
    wait(NULL);
    wait(NULL);
    printf("A: adios\n");
    return 0;
}