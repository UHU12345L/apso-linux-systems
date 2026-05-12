#include <stdio.h>      // printf, perror
#include <sys/types.h>  // tipos como pid_t, key_t
#include <unistd.h>     // fork, execl, getpid, getppid, pipe, read, write, close, sleep, alarm, pause
#include <stdlib.h>     // exit, atoi, rand, srand
#include <signal.h>     // signal, kill, SIGALRM
#include <fcntl.h>      // open, O_RDONLY, O_WRONLY, O_CREAT
#include <sys/stat.h>   // mkfifo
#include <sys/wait.h>   // wait, WEXITSTATUS, WIFEXITED

int avisado=0;
void r12(){
    avisado=1;
}
int main(){

    signal(12,r12);
    int f= open("FIFOBC", O_WRONLY);
    int pidb=getpid();
    write(f,&pidb, sizeof(pidb));
    close(f);
    pause();
    if(avisado==1){
        printf("B: recibi señal de C\n");
    }
    return 0;
}