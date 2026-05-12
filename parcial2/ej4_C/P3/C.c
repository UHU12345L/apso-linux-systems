#include <signal.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
int main(){
    printf("Soy C con pid %d\n", getpid());
    
    int pidb;
    if(read(0,&pidb,sizeof(pidb))==-1) perror("C: error read");
    printf("C: el pid de B es %d\n", pidb);
    

    printf("C: adios\n");
    return 0;
}