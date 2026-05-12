#include <stdio.h>      // printf, perror
#include <sys/types.h>  // tipos como pid_t, key_t
#include <unistd.h>     // fork, execl, getpid, getppid, pipe, read, write, close, sleep, alarm, pause
#include <stdlib.h>     // exit, atoi, rand, srand
#include <signal.h>     // signal, kill, SIGALRM
#include <fcntl.h>      // open, O_RDONLY, O_WRONLY, O_CREAT
#include <sys/stat.h>   // mkfifo
#include <sys/wait.h>   // wait, WEXITSTATUS, WIFEXITED

int main(){
    mkfifo("FIFOBC", 0777);
    
    int vpidb=fork();
    if(vpidb==0){
        execl("B", "B", NULL);
        perror("Error al crear B");
        exit(-1);
    } else if(vpidb==-1){
        perror("Error en el fork");
    }

    int vpidc=fork();
    if(vpidc==0){
        execl("C", "C", NULL);
        perror("Error al crear C");
        exit(-1);
    } else if(vpidc==-1){
        perror("Error en el fork");
    }

    wait(NULL);
    wait(NULL);
    unlink("FIFOBC");
    return 0;
}