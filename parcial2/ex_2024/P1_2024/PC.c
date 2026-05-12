#include <stdio.h>
#include <unistd.h> 
#include <stdlib.h>
#include <sys/wait.h>

int main(){
    printf("Hola soy C con pid %d\n", getpid());

    sleep(2);
    printf("Adios soy C\n");

    return 0;
}