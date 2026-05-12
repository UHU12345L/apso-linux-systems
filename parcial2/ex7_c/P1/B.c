#include <signal.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main(){
    printf("Soy B con pid %d y el de mi padre es %d\n", getpid(),getppid());
    sleep(1);
    printf("Soy B, adios\n");
    return 0;
}