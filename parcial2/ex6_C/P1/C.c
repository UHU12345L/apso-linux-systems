#include <stdio.h>
#include <signal.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <unistd.h>

int main(){
    printf("Hola soy C con pid %d\n",getpid());
    sleep(1);
    printf("C: adios!\n");

    return 0;
}