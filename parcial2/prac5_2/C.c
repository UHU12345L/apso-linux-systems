#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>
#include <fcntl.h>


int activo;

void r10(){activo=1;}
void r12(){activo=0;}  

int main(int argc, char *argv[])
{
    signal(10, r10);
    signal(12, r12);

    int f= open("FIFOAC", O_WRONLY);

    srand(getpid());
    int num1=rand()%5+1;
    int num2=rand()%5+1;
    int num3=rand()%5+1;
    int num4=rand()%5+1;
    int num5=rand()%5+1;
    write(f,&num1,sizeof(num1));
    write(f,&num2,sizeof(num2));
    write(f,&num3,sizeof(num3));
    write(f,&num4,sizeof(num4));
    write(f,&num5,sizeof(num5));
    close(f);

    pause();

    if(activo==1){
        printf("C: he ganado \n");

    }else{
        printf("C: he perdido\n");

    }
    printf("C: terminado\n");


    return 0;
}