#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>
#include <fcntl.h>
#include <sys/wait.h>
//A crea fifo
//A crea pipe ( int tubo[2];pipe(tubo);)
//A crea b
//A lee 5 numeros de pipe con b y muestra
//A lee 5 numeros de fifo con c y muestra
//A calcula medias y encia señal 10 0 12 a B
//A espera a q B finalice (wait), borra fifo, mensaje fin

//B crea c
//B genera 5 numeros aleatorios
//B hace write en pipe
//B espera señal de A
//señal 10 ha ganado y envia señal 12 a C
//señal 12 ha perdido y envia señal 10 a C
//espera a q C termine (wait) y pone mensaje

//C genera 5 numeros aleatorios entre 1 y 5
//C manda numeros por FIFOAC
//C espera señal de B
//señal 10 ha ganado
//señal 12 ha perdido
//mensaje fin


int main()
{
    mkfifo("FIFOAC", 0777);

    int tubo[2];
    pipe(tubo);

    int vpidb = fork();
    if(vpidb == 0){
        char tubo_str[10];
        snprintf(tubo_str, 10, "%d", tubo[1]);
        execl("B", "B", tubo_str, NULL);        
        perror("Error al crear B");
        exit(-1);
    }
    else if(vpidb == -1)
        perror("Error del fork B");

   
    close(tubo[1]);
    int f= open("FIFOAC", O_RDONLY);
    int numerosB[5];
    int numerosC[5];

    for(int i=0;i<5;i++){
        read(tubo[0],&numerosB[i],sizeof(int));
        printf("Numero de B: %d\n", numerosB[i]);
    }

    for(int i=0;i<5;i++){
        read(f,&numerosC[i],sizeof(int));
        printf("Numero de C: %d\n", numerosC[i]);
    }

    float mediaB=0, mediaC=0;

    for(int i=0;i<5;i++){
        mediaB+=numerosB[i];
        mediaC+=numerosC[i];

    }
    mediaB=mediaB/5;
    mediaC=mediaC/5;

    if(mediaB>=mediaC){
        kill(vpidb, 10); 

    }else{
        kill(vpidb, 12);
    }

    wait(NULL);
    unlink("FIFOAC");
    printf("A: terminado\n");


    return 0;
}