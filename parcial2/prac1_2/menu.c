#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>
#include "funciones.h"

int main(){

    int opcion;


    do{
            printf("1.Leer Datos\n");
        printf("2.Visualizar maximo\n");
        printf("3.Calcular seno del maximo\n");
        printf("4.Salir\n");

    scanf("%d",&opcion);
    switch(opcion){

        case 1: leerDatos();
            break;

        case 2:  visualizarMax();
            break;


        case 3: calcularSeno();
            break;

        case 4: exit(0);
    }
    }while (opcion!=4);

}