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
    printf("Soy el proceso B con pid %d\n", getpid());

    struct mtipo1 info;
    key_t clave=ftok("./Makefile",45);
    int cola1=msgget(clave, 0600|IPC_CREAT);

    int vpidc=fork();
    if (vpidc==0){
        execl("C", "C", NULL);
        perror("Error al crear C");
        exit(-1);
    }else if(vpidc==-1){
        perror("Error en el fork");
    }

    for(int i=1;i<6;i++){
  
        sleep(2);
        msgrcv(cola1,&info,sizeof(info)-sizeof(long),1,0);
        if(info.numero==i){
            printf("B pone a tiempo el: %d\n", info.numero);
        }else{
            printf("B NO pone a tiempo el: %d\n", info.numero);

        }

        msgrcv(cola1,&info,sizeof(info)-sizeof(long),2,0);
        if(info.numero==i){
            printf("C pone a tiempo el: %d\n", info.numero);
        }else{
            printf("C NO pone a tiempo el: %d\n", info.numero);

        }
    }
    wait(NULL);
    return 0;
}