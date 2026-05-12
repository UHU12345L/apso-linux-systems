#include <stdio.h>
#include <signal.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/ipc.h>
#include <sys/msg.h>
struct mitipo1
{
    long tipo;
    int num;
};
int main()
{
    printf("Hola soy C con pid %d\n", getpid());
    printf("C:listo\n");
        sleep(1);

     kill(getppid(),12);

    struct mitipo1 info;
  key_t clave = ftok("./Makefile", 45);
    if (clave == (key_t)-1)
        perror("A: error ftok");
    int cola = msgget(clave, 0600 | IPC_CREAT);
    if (cola == -1)
        perror("A: Error msgget");
    
    int procesos=0;
    for (int i = 0; i < 5; i++)
    {
        if(msgrcv(cola,&info,sizeof(info)-sizeof(long),1,0)==-1) perror("C: error leer");

        if(info.num==0 && info.tipo==1) break;
        int recibido=info.num;
        info.num=recibido*2;
        info.tipo=2;
        if (msgsnd(cola, &info, sizeof(info) - sizeof(long), 0) == -1)
            perror("C: error enviar");
    
        procesos++;
    }
    printf("C: adios!\n");

    if(procesos==0){
        exit(0);
    }else if(procesos>0){
        exit(1);
    }
    return 0;
}