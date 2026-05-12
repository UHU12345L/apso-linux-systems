#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
int main(){
    printf("Soy A con pid %d\n", getpid());
    int vpidb=fork();
    if(vpidb==0){
        execl("B","B",NULL);
        perror("A: error execl b");
        exit(-1);

    }else if(vpidb==-1){
        perror("A: error fork b");
    }

    int vpidc=fork();
    if(vpidc==0){
        execl("C","C",NULL);
        perror("A: error execl c");
        exit(-1);

    }else if(vpidc==-1){
        perror("A: error fork c");
    }

    int retorno1;
    int retorno2;

    wait(&retorno1);
    wait(&retorno2);

    if(WIFEXITED(retorno1)){
        int valor=WEXITSTATUS(retorno1);
        printf("A: B devolvio %d\n", valor);
    }
    if(WIFEXITED(retorno2)){
        int valor=WEXITSTATUS(retorno2);
        printf("A: C devolvio %d\n", valor);
    }
    printf("A: adios\n");
    return 0;
}