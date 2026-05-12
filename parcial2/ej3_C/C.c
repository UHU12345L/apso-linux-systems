#include <stdio.h>      // printf, perror
#include <sys/types.h>  // tipos como pid_t, key_t
#include <unistd.h>     // fork, execl, getpid, getppid, pipe, read, write, close, sleep, alarm, pause
#include <stdlib.h>     // exit, atoi, rand, srand
#include <signal.h>     // signal, kill, SIGALRM
#include <fcntl.h>      // open, O_RDONLY, O_WRONLY, O_CREAT
#include <sys/stat.h>   // mkfifo
#include <sys/wait.h>   // wait, WEXITSTATUS, WIFEXITED

int main(){

    int f= open("FIFOBC", O_RDONLY);
    int pidb;
    read(f,&pidb, sizeof(pidb));
    close(f);
    kill(pidb,12);
    printf("C: avise a B\n");
    return 0;
}