#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>
#include "funciones.h"

int main(){

    int opcion;


    do{
            printf("1.Leer Coeficientes\n");
    printf("2.Visualizar Ecuación\n");
    printf("3.Calcular raices\n");
    printf("4.Salir\n");

    scanf("%d",&opcion);
    switch(opcion){
        case 1: leerCoeficientes();
            break;

        case 2:  visualizarEcuacion();
            break;


        case 3: calcularEcuacion();
            break;

        case 4: exit(0);
    }
    }while (opcion!=4);

}