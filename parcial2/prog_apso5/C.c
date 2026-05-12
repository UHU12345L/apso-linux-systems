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

    printf("Soy el proceso C con pid %d y el de mi padre es %d\n",getpid(), getppid());

    //genero el identificador de la cola
    key_t clave= ftok("./Makefile", 45);
    //accedo o creo la cola de mensajes
    int cola1=msgget(clave ,0600| IPC_CREAT);


    //escribir en cola de mensajes
    int recibido=msgrcv(cola1, &info, sizeof(info)-sizeof(long), 1, 0);
    if(recibido!=-1){
        printf("C: He retirado %d de la cola del tipo %ld\n", info.numero, info.tipo);

    } else printf("No hay nada que sacar de la cola\n");

   // msgctl(cola1, IPC_RMID, NULL);
    printf("C: fin de proceso\n");

    return 0;
}