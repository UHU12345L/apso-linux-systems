#include <stdio.h>
#include <unistd.h> 
#include <stdlib.h>
#include <sys/wait.h>

int main(){
    printf("Hola soy B con pid %d\n", getpid());
    int vpidc=fork();
    if (vpidc==0){
        execl("PC", "PC", NULL);
        perror("Error crear c");
        exit(-1);
    }else if(vpidc==-1){
        perror("B: Error fork");
    }


    wait(NULL);

    printf("Adios soy B\n");

    return 0;
}