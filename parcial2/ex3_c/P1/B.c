#include <stdio.h>
#include <signal.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>

int main(){

    printf("Soy el proceso B con pid %d\n", getpid());
    sleep(3);

    printf("B: Adios!\n");
    return 0;
}