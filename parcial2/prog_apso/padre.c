#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>
#include <stdlib.h>

int main()
{
    printf("Hola mundo en C soy padre %d y mi padre es %d\n", getpid(), getppid());
    int vpid = fork(); // valor que devuelve el fork, me copio

    if (vpid == 0)
    {
        //codigo que ejecuta la copia
    //copia se transforma en el hijo. cada vez que quiera que padre cree a un hijo
        //execl(ruta_a_ejecutable, nombre_ejecutable), parametros que le paso)
        
        close(1); //cierra lo que hay en posicion 1 de l atable
        open("f1", O_WRONLY | O_CREAT, 0600);
        int v=execl("hijo", "hijo", NULL);
        //printf("Si esto sale ha fallado execl\n"); //no sale a partir de aqui porque ha funcionado execl
        if (v==-1) 
            perror("error en execl");
    }else if (vpid==-1) 
        perror("error en fork");
        
    printf("soy padre %d y mi padre es %d y ha creado al hijo %d\n", getpid(), getppid(), vpid);
}