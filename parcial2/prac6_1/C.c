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


    srand(getpid());
    for(int i=0;i<10;i++){
        sleep(1);
        int num = rand() % 100 + 1;
        info.tipo=2;
        info.numero=-num;
        //escribir en cola de mensajes
        msgsnd(cola1, &info, sizeof(info)-sizeof(long), IPC_NOWAIT);
    }

   // msgctl(cola1, IPC_RMID, NULL);
    printf("C: fin de proceso\n");

    return 0;
}