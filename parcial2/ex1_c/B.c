#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <sys/msg.h>
/*
A 
crea y borra fifoAB y cola mensjes
llega señal 12 espera a q PC finalice y recoge numero que devuelve su exit
envia señal 10 a PB, espera a que acabe PB y lee info fifoAB
recoge y visualiza valores enviados por pc a cola, num mensajes a leer es num de exti pc
recoge y visualiza valores enviados por pb a cola, num mensajes a leer es num de fifoAB

B
mientras no llegue señal 10 escribe en cola mensajes numeros aleatorios de 0 a 99 a intervalor 1s
llega señal 10 escribe en fifoAB toda la cola de mensajes y finaliza

C
programa alarma de numero aleatorio de segundos entre 3 y 5
mientras no salte alarma escribe numeros aleatorios entre 0 y -99 en cola a intervalor de 1s
cuando llega alarma envia señal 12 a PA y finaliza devolviendo con ext la cantidad de mensajes enviados
*/
struct mtipo1{
    long tipo;
    int numero;
};
int recibido=0;
void r10(){recibido=1;}
int main(){
    printf("Soy el proceso B con pid %d\n", getpid());
    signal(10,r10);
    struct mtipo1 info;
    key_t clave=ftok("./Makefile",45);
    int cola1=msgget(clave,0600|IPC_CREAT);

    int f1=open("fifoAB", O_WRONLY);


    srand(getpid());
    if(recibido!=1){
        sleep(1);
    
        int num=rand()%100+1;
        info.tipo=1;
        info.numero=num;
        msgsnd(cola1, &info, sizeof(info)-sizeof(long), IPC_NOWAIT);
    }else{
        int escribir;
        msgrcv(cola1, &escribir,sizeof(int), 0, 0);
        int f2=write(f1, &escribir,sizeof(int));
        printf("B: fin del proceso\n");
    }

    
    return 0;
}