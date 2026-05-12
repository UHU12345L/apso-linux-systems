#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>
#include <fcntl.h>
#include <sys/wait.h>
int activo;
void r10(){activo=1;}  
void r12(){activo=0;}  

int main(int argc, char *argv[])
{
    signal(10, r10);
    signal(12, r12);


    int vpidc = fork();
    if(vpidc == 0){
        execl("C", "C", NULL);
        perror("Error al crear C");
        exit(-1);
    }
    else if(vpidc == -1)
        perror("Error del fork C");



    int tubo_escritura=atoi(argv[1]);
    srand(getpid());
    int num1=rand()%5+1;
    int num2=rand()%5+1;
    int num3=rand()%5+1;
    int num4=rand()%5+1;
    int num5=rand()%5+1;
    write(tubo_escritura,&num1,sizeof(num1));
    write(tubo_escritura,&num2,sizeof(num2));
    write(tubo_escritura,&num3,sizeof(num3));
    write(tubo_escritura,&num4,sizeof(num4));
    write(tubo_escritura,&num5,sizeof(num5));
    close(tubo_escritura);

    pause();

    if(activo==1){
        printf("B: he ganado\n");
         kill(vpidc, 12);

    }else{
        printf("B: he perdido\n");
        kill(vpidc, 10);

    }

    wait(NULL);
    printf("B: terminado\n");

    return 0;
}