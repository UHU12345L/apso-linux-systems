#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <sys/stat.h>

int llega13 = 0;
void R13()
{
    printf("LLega la señal 13\n");
    // si nadie mas va a escribir quiero salir
    llega13 = 1;
}
int main(int argc, char*argv[])
{
    for (int i=0;i<argc;i++){
        printf("El argumento %d, vale %s\n",i,argv[i]);
    }

    int elpid;
    signal(13, R13);
    int leepipe=dup(2);
    close(2);
    open("/dev/tty",O_WRONLY);

    printf("Soy el proceso B con pid %d\n", getpid());


    read(leepipe,&elpid,sizeof(elpid));

    printf("Fin del proceso B , he recibido %d\n",elpid);

    return 0;
}