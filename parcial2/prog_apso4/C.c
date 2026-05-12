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
int main()
{
    int mipid=getpid();
    signal(13, R13);
    int leepipe=dup(2);
    close(2);
    open("/dev/tty",O_WRONLY);

    printf("Soy el proceso C con pid %d\n", getpid());


    write(leepipe,&mipid,sizeof(mipid));

    printf("Fin del proceso C , he escrito %d\n",mipid);

    return 0;
}