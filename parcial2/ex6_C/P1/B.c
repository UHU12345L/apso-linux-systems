#include <stdio.h>
#include <signal.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <unistd.h>

int main(){
    printf("Hola soy B con pid %d\n",getpid());
    sleep(1);
    printf("B: adios!\n");

    return 0;
}