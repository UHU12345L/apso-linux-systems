#include <signal.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
int main(){
    int escribePipe=dup(2);
    close(2);
    if(open("/dev/tty",O_WRONLY)==-1) perror("Error dev tty");
   
    printf("Soy B con pid %d\n", getpid());
    int pidb=getpid();
    if(write(escribePipe,&pidb,sizeof(pidb))==-1) perror("B: error write");
    if(close(escribePipe)==-1) perror("B: error close");
    printf("B: adios\n");
    return 0;
}