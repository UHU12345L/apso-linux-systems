#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <fcntl.h>

int main()
{
    printf("Bienvenido! Soy el proceso A con pid %d\n", getpid());

    int vpidb = fork();
    if (vpidb == 0)
    {
        close(1);
        open("InfoB", O_WRONLY | O_CREAT, 0600);

        execl("B", "B", NULL);
        perror("Error al crear B");
        exit(-1);
    }
    else if (vpidb == -1)
        perror("Error del fork");

    printf("Soy el proceso A con pid %d y el pid de B es %d\n", getpid(), vpidb);
    sleep(2);

return 0;
}