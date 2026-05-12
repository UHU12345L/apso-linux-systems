#include <stdio.h>
#include <unistd.h> 
#include <stdlib.h>
#include <sys/wait.h>

int main(){
    printf("Hola soy A con pid %d\n", getpid());
    
    int vpidb=fork();
    if (vpidb==0){
        execl("PB", "PB", NULL);
        perror("Error crear b");
        exit(-1);
    }else if(vpidb==-1){
        perror("A: Error fork");
    }

    wait(NULL);
    printf("Adios soy A\n");

    return 0;
}