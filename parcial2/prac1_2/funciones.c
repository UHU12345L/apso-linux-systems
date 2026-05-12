#include "funciones.h"

int datos[10];
int numDatos=0;

void leerDatos(){
    
    numDatos=0;
    int j;
    do{
        printf("Introduce datos hasta -1, máximo 10: \n");
        scanf("%d", &j);
        if(j!= -1){
            datos[numDatos]=j;
            numDatos++;
        }
    }while (j!=-1 && numDatos<10);
}
void visualizarMax(){
    int maxi=datos[0];
    for(int i=1;i<numDatos;i++){
        if(maxi<datos[i]){
            maxi=datos[i];
        }
    }
    printf("Maximo: %d\n", maxi);
}
void calcularSeno(){
    int maxi=datos[0];
    for(int i=1;i<numDatos;i++){
        if(maxi<datos[i]){
            maxi=datos[i];
        }
    }
    double senito=sin(maxi);
    printf("Seno: %f\n", senito);
}