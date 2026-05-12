#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <fcntl.h>

int main()
{
    printf("Bienvenido! Soy el proceso B con pid %d\n", getpid());

    srand(getpid());
    int numero=rand()%10+1;
    int vpidc = fork();
    if (vpidc == 0)
    {
        char num_str[10];
        snprintf(num_str,10,"%d",numero);
        close(1);
        open("/dev/tty",O_WRONLY);
        execl("C", "C", num_str, NULL);
        perror("Error al crear C");
        exit(-1);
    }
    else if (vpidc == -1)
        perror("Error del fork");

    printf("Soy el proceso B con pid %d, el pid de A es %d y el de C es %d\n", getpid(),getppid(),vpidc);

    sleep(1);
return 0;
}