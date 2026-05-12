#include <stdio.h>
#include <signal.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>
int main(){

    printf("Soy el proceso C con pid %d\n", getpid());
    sleep(3);

    printf("C: Adios!\n");
    return 0;
}