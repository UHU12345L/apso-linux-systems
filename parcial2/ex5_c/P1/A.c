 #include <stdio.h>
 #include <unistd.h>
 #include <stdlib.h>
 #include <sys/wait.h> 
 int main(){
    printf("Soy el proceso A con pid %d \n", getpid());
    
    int vpidb=fork();

    if(vpidb==0){
        execl("B", "B", NULL);
        perror("A: error en execl b");
        exit(-1);

    }else if (vpidb==-1) perror("A: error fork b");

    int vpidc=fork();

    if(vpidc==0){
        execl("C", "C", NULL);
        perror("A: error en execl c");
        exit(-1);

    }else if (vpidc==-1) perror("A: error fork c");

    wait(NULL);
    wait(NULL);
    printf("A: adios!\n");

    return 0;
 }