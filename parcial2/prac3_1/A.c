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
        execl("B","B",NULL);
        perror("Error al crear B");
        exit(-1);
    }
    else if(vpidb==-1)
        perror("Error del fork");


    int vpidc=fork();
    if(vpidc==0){
        close(1);
        open("infoc",O_WRONLY | O_CREAT, 0600);
        execl("C","C",NULL);
        perror("Error al crear C");
        exit(-1);
    }
    else if(vpidc==-1)
        perror("Error del fork");


    printf("A: hijos creados\n");
    printf("A: pid de B: %d pid de C %d\n", vpidb,vpidc);

    sleep(4);
    return 0;

}   
