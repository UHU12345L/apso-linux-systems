#include <stdio.h>      // printf, perror
#include <sys/types.h>  // tipos como pid_t, key_t
#include <unistd.h>     // fork, execl, getpid, getppid, pipe, read, write, close, sleep, alarm, pause
#include <stdlib.h>     // exit, atoi, rand, srand
#include <signal.h>     // signal, kill, SIGALRM
#include <fcntl.h>      // open, O_RDONLY, O_WRONLY, O_CREAT
#include <sys/stat.h>   // mkfifo
#include <sys/wait.h>   // wait, WEXITSTATUS, WIFEXITED

void r15(){}
void r20(){}
void r22(){}

int main(){

    signal(15, r15);
    signal(20, r20);
    signal(22, r22);

    char pidA_str[10];
    snprintf(pidA_str, 10, "%d", getpid());

    int vpidb=fork();
    if(vpidb==0){
        execl("B","B", pidA_str, NULL);
        perror("Error al crear B");
        exit(-1);
    }

    int vpidc=fork();
    if(vpidc==0){
        execl("C", "C",pidA_str, NULL);
        perror("Error al crear C");
        exit (-1);
    }
    sleep(1);
    printf("Mensaje 1 de A\n");

    kill(vpidb,10);
    pause();
    kill(vpidc,12);
    pause();
    kill(vpidb,16);
    pause();
    wait(NULL);
    wait(NULL);
    printf("Mensaje 2 de A\n");
    return 0;
}