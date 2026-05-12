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

    printf("Soy el proceso A con pid %d\n", getpid());
    struct mtipo1 info;
    key_t clave=ftok("./Makefile", 45);
    int cola1=msgget(clave, 0600 | IPC_CREAT);

    int vpidb=fork();
    if(vpidb==0){
        execl("B", "B", NULL);
        perror("Error al crear B");
        exit(-1);
    }else if(vpidb==-1){
        perror("Error en el frok");
    }

    for(int i=1;i<6;i++){
        sleep(1);
        info.tipo=1;
        info.numero=i;
        msgsnd(cola1, &info,sizeof(info)-sizeof(long), 0);
    }
    wait(NULL);
    msgctl(cola1, IPC_RMID,NULL);
    return 0;
}