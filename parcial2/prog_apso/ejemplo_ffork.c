#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main()
{
    printf("Hola mundo en C soy el proceso %d y mi padre es %d\n", getpid(), getppid());
    int vpid = fork(); // valor que devuelve el fork

    if (vpid == 0)
    {
        printf("Soy la copia,  el proceso %d y mi padre es %d\n", getpid(), getppid());
    }
    else
    {
        printf("Soy el padre,  el proceso %d y mi padre es %d\n", getpid(), getppid());
    }
}