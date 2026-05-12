#include <signal.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
int main(){
    printf("Soy A con pid %d\n", getpid());

    int tubo[2];
    if(pipe(tubo)==-1)perror("Error pipe");

    int vpidb=fork();
    if(vpidb==0){
        close(tubo[0]); 
        close(2);
        dup(tubo[1]);
        close(tubo[1]);
        close(1);
        if(open("infoB", O_WRONLY | O_CREAT,0600)==-1) perror("Error open");
        execl("B","B", NULL);
        perror("Error execl");
        exit(-1);

    }else if(vpidb==-1){
        perror("Error en fork");
    }

    int vpidc=fork();
    if(vpidc==0){
        close(tubo[1]); 
        close(0);
        dup(tubo[0]);
        close(tubo[0]);
        execl("C","C", NULL);
        perror("Error execl");
        exit(-1);

    }else if(vpidc==-1){
        perror("Error en fork");
    }
    if(close(tubo[0])==-1) perror("Error close tubo0");
    if(close(tubo[1])==-1) perror("Error close tubo1");
    
    wait(NULL);
    wait(NULL);
    printf("A: adios\n");
    return 0;
}