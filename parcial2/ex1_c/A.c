#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <sys/msg.h>
#include <sys/stat.h>

/*
A 
crea y borra fifoAB y cola mensjes
llega señal 12 espera a q PC finalice y recoge numero que devuelve su exit
envia señal 10 a PB, espera a que acabe PB y lee info fifoAB
recoge y visualiza valores enviados por pc a cola, num mensajes a leer es num de exti pc
recoge y visualiza valores enviados por pb a cola, num mensajes a leer es num de fifoAB
*/
int recibe12=0;
void r12(){recibe12=1;}
struct mtipo1{
    long tipo;
    int numero;
};

int main(){
    printf("Soy el proceso A con pid %d\n", getpid());
    signal(12,r12);

    struct mtipo1 info;
    key_t clave=ftok("./Makefile",45);
    int cola1=msgget(clave,0600|IPC_CREAT);

    int vpidb=fork();
    if(vpidb==0){
        execl("B","B",NULL);
        perror("Error al crear B");
        exit(-1);

    }else if(vpidb==-1)
        perror("Error en el fork");
    

    int vpidc=fork();
    if(vpidc==0){
        execl("C","C",NULL);
        perror("Error al crear C");
        exit(-1);

    }else if(vpidc==-1)
        perror("Error en el fork");

    
    mkfifo("fifoAB", 0777);

    if(recibe12==1){
        wait(NULL);
    }
    kill(vpidb,10);

    wait(NULL);
    int f1=open("fifoAB", O_WRONLY);
    int leer;
    int f2=read(f1, &leer,sizeof(int));

    
    if(unlink("fifoAB")==-1) perror("Error al borrar la fifo");
    msgctl(cola1, IPC_RMID,NULL);

    printf("A: fin del proceso\n");

    return 0;
}