#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>
#include "funciones.h"

int coef1=0;
int coef2=0;
int coef3=0;

void leerCoeficientes(){ 
    printf("Introduce tres coeficientes de una ecuación de segundo grado");
    scanf("%d", &coef1);
    scanf("%d" ,&coef2);
    scanf("%d", &coef3);
}

void visualizarEcuacion(){
    printf("Última ecuación leída desde teclado: %dx²+%dx+%d\n",coef1,coef2,coef3);
}

void calcularEcuacion(){
    double ecuacion1=(-coef2+sqrt(((coef2*coef2)-4*coef1*coef3)))/(2*coef1);
    double ecuacion2=(-coef2-sqrt(((coef2*coef2)-4*coef1*coef3)))/(2*coef1);

    if(((coef2*coef2)-4*coef1*coef3) <0 ){
        printf("No hay raices\n");
    }else if(((coef2*coef2)-4*coef1*coef3) ==0){
        double sol_doble=-coef2/(2.0*coef1);
        printf("Hay una raiz doble %f\n",sol_doble);
    }

    else{
        printf("Raiz 1: %f\n",ecuacion1);
        printf("Raiz 2: %f\n",ecuacion2);

    }
}