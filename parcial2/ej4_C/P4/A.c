#include <signal.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>

int llega12 = 0;
void r12(){ llega12 = 1; }

int llega16 = 0;
void r16(){ llega16 = 1; }

int llega23 = 0;
void r23(){ llega23 = 1; }

int main(){
    signal(12, r12);
    signal(16, r16);
    signal(23, r23);

    int vpidb = fork();
    if(vpidb == 0){
        execl("B","B",NULL);
        perror("Error execl B");
        exit(-1);
    } else if(vpidb == -1)
        perror("Error fork B");

    int vpidc = fork();
    if(vpidc == 0){
        execl("C","C",NULL);
        perror("Error execl C");
        exit(-1);
    } else if(vpidc == -1)
        perror("Error fork C");

    sleep(1); // dar tiempo a B y C a llegar a su pause

    printf("Primer mensaje (A)\n");

    kill(vpidb, 10);          // avisa a B
    while(!llega12) pause();  // espera señal 12 de B

    kill(vpidc, 22);          // avisa a C
    while(!llega23) pause();  // espera señal 23 de C

    kill(vpidb, 10);          // avisa a B segunda vez
    while(!llega16) pause();  // espera señal 16 de B

    printf("Quinto mensaje (A)\n");

    wait(NULL);
    wait(NULL);
    return 0;
}