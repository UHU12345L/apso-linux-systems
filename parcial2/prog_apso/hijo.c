#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main(){

    for (int i=0;i<5;i++){
            printf("Soy el proceso hijo con el proceso %d y mi padre es %d\n", getpid(), getppid());

    }
    return 0;
}