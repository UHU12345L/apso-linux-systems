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
    struct mtipo1 info;
    printf("Soy el proceso B con pid %d y el de mi padre es %d\n",getpid(), getppid());

    //genero el identificador de la cola
    key_t clave= ftok("./Makefile", 45);
    //accedo o creo la cola de mensajes
    int cola1=msgget(clave ,0600| IPC_CREAT);

    info.tipo=1;
    info.numero=10;
    //escribir en cola de mensajes
    msgsnd(cola1, &info, sizeof(info)-sizeof(long), IPC_NOWAIT);

    //envio numeros con tipo 3 a a
    for(int i=0;i<2;i++){
        sleep(1);
        info.tipo=3;
        info.numero=100;
        msgsnd(cola1, &info, sizeof(info)-sizeof(long), IPC_NOWAIT);
    }
    printf("B: fin de proceso\n");

    return 0;
}