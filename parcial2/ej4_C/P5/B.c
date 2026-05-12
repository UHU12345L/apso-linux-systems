#include <signal.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/msg.h>
struct mitipo{
    long tipo;
    int num;
};
int llega15=0;
void r15(){
    llega15=1;
}
int main(){
    sleep(1);
    kill(getppid(),10);
    srand(getpid());
    printf("Soy B con pid %d\n", getpid());
    struct mitipo info;
    key_t clave=ftok("./Makefile",45);
    int cola=msgget(clave,0600|IPC_CREAT);

    while(!llega15){
info.tipo=1;
    info.num=rand()%50+1;
    if(msgsnd(cola, &info, sizeof(info)-sizeof(long),0)==-1) perror("Error msgctl");

    }
    
    printf("B: adios\n");
    if(msgctl(cola, IPC_RMID,NULL)==-1) perror("Error msgctl");

    return 0;
}