#include<stdio.h>
#include <unistd.h>

int main(){
    printf("Soy el proceso C con pid %d\n", getpid());

    
    printf("Adios, Soy el proceso C\n");

}