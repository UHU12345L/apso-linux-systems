#include <signal.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h> 
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
struct mitipo{
    long tipo;
    int num;
};
int main(){
    printf("Soy A con pid %d\n", getpid());
    srand(getpid());
    struct mitipo info;
    if(mkfifo("fifoAB", 0777)==-1) perror("Error mkfifo");
   

    key_t clave=ftok("./Makefile",45);
    if(clave==(key_t)-1) perror("Error ftok");
    int cola=msgget(clave, 0600|IPC_CREAT);

    int vpidb=fork();
    if(vpidb==0){
        execl("B","B", NULL);
        perror("Error execl b");
        exit(-1);

    }else if(vpidb==-1){
        perror("Error fork b");
    }

    int vpidc=fork();
    if(vpidc==0){
        execl("C","C", NULL);
        perror("Error execl c");
        exit(-1);

    }else if(vpidc==-1){
        perror("Error fork c");
    }

     int f=open("fifoAB", O_WRONLY);
    if(f==-1) perror("Error open fifo");
    int escribir=rand()%20+1;
    if(write(f,&escribir, sizeof(escribir))==-1) perror("A: Error escribir");

    wait(NULL);
    wait(NULL);

    if(close(f)==-1) perror("Error cerrar fifo");
    if(unlink("fifoAB")==-1) perror("Error unlink");
    if(msgctl(cola, IPC_RMID,NULL)==-1) perror("Error msgctl");
    printf("A: adios\n");
    
    return 0;
}