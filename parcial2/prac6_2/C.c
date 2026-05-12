#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <sys/msg.h>
struct mtipo1{
    long tipo;
    int numero;
};
int main(){
    printf("Soy el proceso C con pid %d\n", getpid());

    struct mtipo1 info;
    key_t clave=ftok("./Makefile",45);
    int cola1=msgget(clave, 0600|IPC_CREAT);

    for(int i=1;i<6;i++){
        info.tipo=2;
        info.numero=i;
        sleep(1);
        msgsnd(cola1,&info,sizeof(info)-sizeof(long),0);
    }
    return 0;
}