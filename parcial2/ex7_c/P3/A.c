#include <signal.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/ipc.h>
#include <sys/msg.h>
struct mitipo{
    long tipo;
    int num;
};
int crecibido=0;
void r12(){
    crecibido=1;
}
int main(){
    signal(12,r12);
    printf("Soy A con pid %d\n", getpid());
    srand(getpid());
    if(mkfifo("fifoAB", 0777)==-1) perror("A: error crear fifo");
    key_t clave=ftok("./Makefile",45);
    if(clave==(key_t)-1) perror("A: Error ftok");
    int cola=msgget(clave,0600|IPC_CREAT);
    if(cola==-1) perror("A: Error msgget");
    struct mitipo info;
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

    int f=open("fifoAB", O_WRONLY);
    if(f==-1) perror("A: error open");
    int escribir=rand()%10+1;
    if( write(f, &escribir, sizeof(escribir))==-1 )perror("A: error write");
    if(close(f)==-1) perror("A: erro close fifo");
    while (!crecibido)pause();
    printf("A: todos han terminado su trabajo\n");
    
    wait(NULL);
    wait(NULL);
    printf("Soy A, adios\n");

    if(unlink("fifoAB")==-1) perror("A: error unlink");
    if(msgctl(cola,IPC_RMID,NULL)==-1) perror("A: error msgctl");
    return 0;
}