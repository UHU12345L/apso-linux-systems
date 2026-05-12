#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

int main(){
    printf("Soy el proceso B con pid %d y el de mi padre es %d\n",getpid(), getppid());

    int vpidc=fork();
    if(vpidc==0){
        execl("Copia","Copia",NULL);
        perror("Error al crear Copia");
        exit(-1);
    }
    else if(vpidc==-1)
        perror("Error del fork");


    for (int i=0;i<3;i++){
        printf("Soy el proceso B mi pid es %d y el de mi copia es %d\n",getpid(), vpidc);
        sleep(1);
    }

    return 0;
}