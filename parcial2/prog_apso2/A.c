#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
int main(){
    printf("Soy el proceso A, con pid %d\n", getpid());
    
    int vpid=fork(); //hago copia de mi mismo
    if(vpid==0){
        execl("B","B",NULL); //la copia de A se transforma en B
        perror("Error en el execl: "); 
        exit(-1); //evitar que siga haciendo cosas si execl mal

    }else if(vpid==-1){
        perror("Error de fork");
    }

    printf("A:  he creado a B con pid %d\n", vpid);
    vpid=fork(); //hago copia de mi mismo
    if(vpid==0){
        execl("C","C",NULL); //la copia de A se transforma en B
        perror("Error en el execl: "); 
        exit(-1); //evitar que siga haciendo cosas si execl mal

    }else if(vpid==-1){
        perror("Error de fork");
    }
    printf("A:  he creado a C con pid %d\n", vpid);

    int retorno; //variable donde almaceno lo que me da hijo
    int fin=wait(&retorno);

    if(WIFEXITED(retorno)) {
        printf("Ha terminado %d esperando %d\n", fin, WEXITSTATUS(retorno));
    
    }else if(WIFSIGNALED(retorno)){
        printf("Lo mata la señal %d\n", WTERMSIG(retorno));
    }else {
        printf("Termina no bien\n");
    }
    printf("A: Ha terminado %d\n", fin);
    fin=wait(&retorno);
    printf("A: Ha terminado %d\n", fin);
    printf("finaliza A\n");
    return 0;
}