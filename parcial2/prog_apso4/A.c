#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <sys/stat.h>
int llega13 = 0;
void R13()
{
    printf("LLega la señal 13\n");
    // si nadie mas va a escribir quiero salir
    llega13 = 1;
}
int main(int argc, char*argv[])
{
    for (int i=0;i<argc;i++){
        printf("El argumento %d, vale %s\n",i,argv[i]);
    }


    signal(13, R13);

    printf("Soy el proceso A con pid %d\n", getpid());

    int tubo[2];
    pipe(tubo);

    int vpidb = fork(); //una copia de mi mismo
    if (vpidb == 0)
    {
        //estoy en la copia, me he replicado a mi mismo
        //aqui estoy comunicado, con execl ya no porq solo se conserva T,P,P
        //quiero el puntero de lectua en alguna de esas tres posiciones
        close(2);
        dup (tubo[0]);
        execl("B", "B", "p1","p2","p3",NULL); //sustituye A por B
        perror("Error al crear B"); //porque si he llegado aqui es que error
        exit(-1);
    }
    else if (vpidb == -1)
        perror("Error del fork");

    printf("a: proceso B creado con pid %d\n", vpidb);

    close(tubo[0]);
    write(tubo[1],&vpidb,sizeof(vpidb));

    int vpidc = fork(); //una copia de mi mismo
    if (vpidc == 0)
    {
        //estoy en la copia, me he replicado a mi mismo
        //aqui estoy comunicado, con execl ya no porq solo se conserva T,P,P
        //quiero el puntero de lectua en alguna de esas tres posiciones
        close(2);
        dup (tubo[1]);
        execl("C", "C", NULL); //sustituye A por B
        perror("Error al crear C"); //porque si he llegado aqui es que error
        exit(-1);
    }
    else if (vpidc == -1)
        perror("Error del fork");

    printf("a: proceso C creado con pid %d\n", vpidc);

    close(tubo[0]);
    close(tubo[1]);
    wait(NULL);
    wait(NULL);
    printf("a: fin de A\n");
    
    return 0;
}