 #include <stdio.h>
 #include <unistd.h>
 #include <stdlib.h>
 #include <sys/wait.h> 
 
 int main(){
    printf("Soy el proceso C con pid %d \n", getpid());
    sleep(1);
    printf("C: adios!\n");

    return 0;
 }