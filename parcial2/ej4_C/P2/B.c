#include <signal.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h> 
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>
#include <stdlib.h>
struct mitipo{
    long tipo;
    int num;
};
int main(){
    printf("Soy B con pid %d\n", getpid());

    struct mitipo info;
    int f=open("fifoAB", O_RDONLY);
    if(f==-1) perror("Error open fifo");

    key_t clave=ftok("./Makefile",45);
    if(clave==(key_t)-1) perror("Error ftok");
    int cola=msgget(clave, 0600|IPC_CREAT);

    int leer;
    if(read(f,&leer, sizeof(leer))==-1) perror("B: Error leer");

    info.num=leer*3;
    info.tipo=1;

    if(msgsnd(cola, &info, sizeof(info)-sizeof(long), 0)==-1) perror("B: error escribir");

    info.num=getpid();
    info.tipo=2;
    if(msgsnd(cola, &info, sizeof(info)-sizeof(long), 0)==-1) perror("B: error escribir");

    printf("B: adios\n");
    if(close(f)==-1) perror("Error cerrar fifo");

    return 0;
}