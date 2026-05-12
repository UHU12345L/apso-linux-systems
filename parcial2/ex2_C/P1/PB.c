#include<stdio.h>
#include <unistd.h>



int main(){
    printf("Soy el proceso B con pid %d\n", getpid());

    
    printf("Adios, Soy el proceso B\n");

}