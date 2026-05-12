#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>
#include <fcntl.h>

void r12(){} //despertar pause
void r15(){}
int main()
{
    //B manda señal 12 y 15
    signal(12, r12);
    signal(15, r15);

    mkfifo("FIFOBC", 0777);

    int tubo[2];
    pipe(tubo);

    char pidA_str[10];
    snprintf(pidA_str, 10, "%d", getpid());

    int vpidb = fork();
    if(vpidb == 0){
        char tubo_str[10];
        snprintf(tubo_str, 10, "%d", tubo[0]);
        execl("B", "B", pidA_str, tubo_str, NULL);        
        perror("Error al crear B");
        exit(-1);
    }
    else if(vpidb == -1)
        perror("Error del fork B");

   
    int vpidc = fork();
    if(vpidc == 0){
        execl("C", "C", pidA_str, NULL);
        perror("Error al crear C");
        exit(-1);
    }
    else if(vpidc == -1)
        perror("Error del fork C");

    close (tubo[0]);
    write(tubo[1],&vpidc,sizeof(vpidc));
    close (tubo[1]);
    sleep(1);

    printf("Primer Mensaje\n");

    kill(vpidb, 10); //avisar a B para segundo
    pause();

    kill(vpidc, 10); //avisar a C para los suyos
    pause();


    printf("Ultimo Mensaje\n");
    unlink("FIFOBC");


    return 0;
}