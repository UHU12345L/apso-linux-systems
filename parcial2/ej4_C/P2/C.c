#include <signal.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h> 
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>
#include <stdlib.h>
struct mitipo{
    long tipo;
    int num;
};
int main(){
    struct mitipo info;
    key_t clave=ftok("./Makefile",45);
    if(clave==(key_t)-1) perror("Error ftok");
    int cola=msgget(clave, 0600|IPC_CREAT);

    printf("Soy C con pid %d\n", getpid());
    if(msgrcv(cola, &info, sizeof(info)-sizeof(long), 1, 0)==-1) perror("C: error leer numero");

    printf("Numero es: %d\n", info.num);
    if(msgrcv(cola, &info, sizeof(info)-sizeof(long), 2, 0)==-1) perror("C: error leer pidb");
    printf("Pidb es: %d\n", info.num);


    printf("C: adios\n");

    return 0;
}