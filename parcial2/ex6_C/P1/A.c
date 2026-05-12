#include <stdio.h>
#include <signal.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <unistd.h>
int main(){
    printf("Hola soy A con pid %d\n",getpid());
    int vpidb=fork();
    if(vpidb==0){
        execl("B","B", NULL);
        perror("Error en execl B");
        exit(-1);

    }else if(vpidb==-1){
        perror("Error en el fork B");
    }
    
    int vpidc=fork();
    if(vpidc==0){
        execl("C","C", NULL);
        perror("Error en execl C");
        exit(-1);

    }else if(vpidc==-1){
        perror("Error en el fork C");
    }
    
    wait(NULL);
    wait(NULL);
    printf("A: adios!\n");
    return 0;
}