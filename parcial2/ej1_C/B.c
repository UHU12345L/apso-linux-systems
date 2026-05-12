#include <stdio.h>      // printf, perror
#include <sys/types.h>  // tipos como pid_t, key_t
#include <unistd.h>     // fork, execl, getpid, getppid, pipe, read, write, close, sleep, alarm, pause
#include <stdlib.h>     // exit, atoi, rand, srand
#include <signal.h>     // signal, kill, SIGALRM
#include <fcntl.h>      // open, O_RDONLY, O_WRONLY, O_CREAT
#include <sys/stat.h>   // mkfifo
#include <sys/wait.h>   // wait, WEXITSTATUS, WIFEXITED

void r10(){}
void r16(){}
int main(){

    signal(10, r10);
    signal(16, r16);

    pause();
    printf("Mensaje 1 de B\n");
    kill(getppid(),15);
    pause();
    printf("Mensaje 2 de B \n");
    kill(getppid(), 20);
    return 0;
}