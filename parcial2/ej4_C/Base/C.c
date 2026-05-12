#include <signal.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>
int main(){
    printf("Soy C con pid %d\n", getpid());

    

    printf("C: adios\n");
    return 0;
}