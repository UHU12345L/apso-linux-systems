#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

int main(){
  
  
  
  for (int i=0;i<3;i++){
        printf("Soy el proceso B copia mi pid es %d y el de mi padre es %d\n",getpid(),getppid());
        sleep(1);
    }

    return 0;
}