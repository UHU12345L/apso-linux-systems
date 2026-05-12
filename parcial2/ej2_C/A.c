#include <stdio.h>      // printf, perror
#include <sys/types.h>  // tipos como pid_t, key_t
#include <unistd.h>     // fork, execl, getpid, getppid, pipe, read, write, close, sleep, alarm, pause
#include <stdlib.h>     // exit, atoi, rand, srand
#include <signal.h>     // signal, kill, SIGALRM
#include <fcntl.h>      // open, O_RDONLY, O_WRONLY, O_CREAT
#include <sys/stat.h>   // mkfifo
#include <sys/wait.h>   // wait, WEXITSTATUS, WIFEXITED

int main(){


    int tubo[2];
    pipe(tubo);

    int vpidb=fork();
    if(vpidb==0){
        char tubo_str[10];
        snprintf(tubo_str,10,"%d",tubo[1]);
        execl("B","B", tubo_str, NULL); //execl tiene que coger string
        perror("Error al crear B");
        exit(-1);
    }

    int numeros[3];
    close(tubo[1]);
    for(int i=0; i<3;i++){
        read(tubo[0], &numeros[i],sizeof(numeros[i]));
    }

    int suma=numeros[0]+numeros[1]+numeros[2];
    printf("Los numeros son: %d %d %d y la suma es %d \n", numeros[0], numeros[1], numeros[2], suma);
    return 0;
}