#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

int main(){
    printf("Soy el proceso C con pid %d y el de mi padre es %d\n",getpid(), getppid());

    return 0;
}