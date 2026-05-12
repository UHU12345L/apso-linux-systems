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
void r16(){
    crecibido=1;
}
int main(){
    signal(16,r16);
    printf("Soy B con pid %d y el de mi padre es %d\n", getpid(),getppid());
    int f=open("fifoAB", O_RDONLY);
    if(f==-1) perror("B: error open");
    int recibir;
    if( read(f, &recibir, sizeof(recibir))==-1 )perror("B: error read");
    if(close(f)==-1) perror("B: error close fifo");
    key_t clave=ftok("./Makefile",45);
    if(clave==(key_t)-1) perror("A: Error ftok");
    int cola=msgget(clave,0600|IPC_CREAT);
    if(cola==-1) perror("A: Error msgget");
    
    struct mitipo info;
    info.tipo=1;
    info.num=recibir;
    if(msgsnd(cola, &info, sizeof(info)-sizeof(long),0)==-1) perror("B: error enviar primer mensaje");

    info.tipo=2;
    info.num=getpid();
    if(msgsnd(cola, &info, sizeof(info)-sizeof(long),0)==-1) perror("B: error enviar segundo mensaje");

    while (!crecibido)pause();
    printf("Soy B, adios\n");
    return 0;
}