#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

int main(int argc, char *argv[])
{
    int numero=atoi(argv[1]);
    printf("Bienvenido! Soy el proceso C con pid %d, el de mi padre (B) es: %d y el numero es: %d\n", getpid(),getppid(),numero);
return 0;
}