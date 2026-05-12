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
    printf("Soy el proceso A con pid%d\n", getpid());
    struct mtipo1 info;

    //genero el identificador de la cola
    key_t clave= ftok("./Makefile", 45);
    //accedo o creo la cola de mensajes
    int cola1=msgget(clave ,0600| IPC_CREAT);
    int vpidb=fork();

    if(vpidb==0){
        execl("B","B",NULL); //1er argumento ruta, 2º argumento nombre
        perror("Error al crear B");
        exit(-1);
    }
    else if(vpidb==-1)
        perror("Error del fork");


    int vpidc=fork();
    if(vpidc==0){
        execl("C","C",NULL);
        perror("Error al crear C");
        exit(-1);
    }
    else if(vpidc==-1)
        perror("Error del fork");


    printf("A: hijos creados\n");
    printf("A: pid de B: %d pid de C %d\n", vpidb,vpidc);


    for(int i=0;i<10;i++){
        msgrcv(cola1, &info, sizeof(info)-sizeof(long), 1, 0);
        printf("A: numero de B: %d\n", info.numero);
        msgrcv(cola1, &info, sizeof(info)-sizeof(long), 2, 0);
        printf("A: numero de C: %d\n", info.numero);

    }  
    wait(NULL);
    wait(NULL);
    //DESTRUIR COLA AL FINAL
    msgctl(cola1, IPC_RMID,NULL);
    printf("A: fin de proceso\n");
    return 0;

}   
