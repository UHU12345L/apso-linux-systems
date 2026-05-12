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

int seguir=1;
int contador=0;
void r14(){seguir=0;}
struct mtipo1{
    long tipo;
    int numero;
};

int main(){
    printf("Soy el proceso C con pid %d\n", getpid());

    struct mtipo1 info;
    key_t clave=ftok("./Makefile",45);
    int cola1=msgget(clave,0600|IPC_CREAT);

    srand(getpid());
    int segundos = rand() % 3 + 3; // entre 3 y 5
    signal(14, r14);
    alarm(segundos);

    while(seguir){
        sleep(1);
        if(seguir){
            int num=-(rand()%100);
            info.tipo=2;
            info.numero=num;
            msgsnd(cola1, &info, sizeof(info)-sizeof(long),0);
            printf("PC escribe %d\n",info.numero);
            contador++;
        }
    }
    printf("C: fin del proceso\n");

    kill(getppid(),12);
    exit(contador);

    return 0;
}