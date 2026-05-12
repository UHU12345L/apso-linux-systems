#include <signal.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/msg.h>
int blist=0;
int clist=0;
int seguir=1;
void r10(){blist=1;}
void r12(){clist=1;}
void r14(){seguir=0;}

struct mitipo{
    long tipo;
    int num;
};
int main(){
    srand(getpid());
    signal(r10,10);
    signal(r12,12);
    signal(SIGALRM,r14);
    printf("Soy A con pid %d\n", getpid());

    struct mitipo info;
    key_t clave=ftok("./Makefile",45);
    int cola=msgget(clave,0600|IPC_CREAT);

    int vpidb=fork();
    if(vpidb==0){
        execl("B","B", NULL);
        perror("Error execl");
        exit(-1);

    }else if(vpidb==-1){
        perror("Error en fork");
    }

    int vpidc=fork();
    if(vpidc==0){
        execl("C","C", NULL);
        perror("Error execl");
        exit(-1);

    }else if(vpidc==-1){
        perror("Error en fork");
    }

    while(!blist || !clist){sleep(1);}
    int segunditos=rand()%6+5;
    alarm(segunditos);
    while(seguir) pause();
    if(seguir) kill(vpidc,15);
    wait(NULL);
    wait(NULL);
    if(msgctl(cola, IPC_RMID,NULL)==-1) perror("Error msgctl");
    printf("A: adios\n");
    return 0;
}