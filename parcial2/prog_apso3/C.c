#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <fcntl.h>
#include<sys/stat.h>
int main(){
    printf("Soy el proceso C con pid %d\n", getpid());
    sleep(5);
    int f1=open("fifo1",O_RDONLY);
    if(f1==-1) perror("C: error al abrir la fifo");
    
    sleep(2);
    printf("C: fifo abierta para leer \n");

    sleep(2);
    int pidb;
    if(read(f1, &pidb, sizeof(int))>0 ){
        printf("C ha leido \n");
    } else{
        printf("c: no hay quien quiera escribir\n");
    }
    printf("C: he leido %d\n",pidb);

    printf("Fin del proceso C\n");
    close(f1);
    return 0;
}