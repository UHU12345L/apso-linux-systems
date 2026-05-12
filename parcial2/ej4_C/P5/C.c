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
    signal(15,r15);
    kill(getppid(),12);
    printf("Soy C con pid %d\n", getpid());
    struct mitipo info;
    key_t clave=ftok("./Makefile",45);
    int cola=msgget(clave,0600|IPC_CREAT);
    
    if(msgrcv(cola, &info, sizeof(info)-sizeof(long),1,IPC_NOWAIT)==-1) perror("Error msgctl");


    
    printf("C: leido %d\n", info.num);
    sleep(2);
    while(!llega15){
        sleep(1);
    }
    if(llega15){kill()}
    printf("C: adios\n");
    return 0;
}