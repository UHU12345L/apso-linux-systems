#include <stdio.h>      // printf, perror
#include <sys/types.h>  // tipos como pid_t, key_t
#include <unistd.h>     // fork, execl, getpid, getppid, pipe, read, write, close, sleep, alarm, pause
#include <stdlib.h>     // exit, atoi, rand, srand
#include <signal.h>     // signal, kill, SIGALRM
#include <fcntl.h>      // open, O_RDONLY, O_WRONLY, O_CREAT
#include <sys/stat.h>   // mkfifo
#include <sys/wait.h>   // wait, WEXITSTATUS, WIFEXITED

int main(int argc, char *argv[]){
    int tubo_escritura=atoi(argv[1]);
    srand(getpid());

    for(int i=0; i<3;i++){
        int numero=rand()%100+1;
        write(tubo_escritura, &numero,sizeof(numero));

    }
    close(tubo_escritura);
    return 0;
}