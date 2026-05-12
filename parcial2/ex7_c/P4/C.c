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
int main(){
    printf("Soy C con pid %d y el de mi padre es %d\n", getpid(),getppid());
   
   key_t clave=ftok("./Makefile",45);
    if(clave==(key_t)-1) perror("A: Error ftok");
    int cola=msgget(clave,0600|IPC_CREAT);
    if(cola==-1) perror("A: Error msgget");
    
    struct mitipo info;

    if(msgrcv(cola, &info, sizeof(info)-sizeof(long),1,0)==-1) perror("B: error enviar segundo mensaje");
    printf("C: numero es %d\n", info.num);
    if(msgrcv(cola, &info, sizeof(info)-sizeof(long),2,0)==-1) perror("B: error enviar segundo mensaje");
    int pidb=info.num;
    printf("C: el pid de B es %d\n", pidb);

    printf("Soy C, adios\n");
    if(kill(pidb,16)==-1)perror("C: error kill b");
    if(kill(getppid(),12)==-1)perror("C: error kill c");
    return 0;
}