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
    signal(13, R13);
    printf("Soy el proceso B con pid %d\n", getpid());

    int f1 = open("fifo1", O_WRONLY);
    sleep(2);
    printf("B: fifo abierta para escribir \n");

    int mipid = getpid();
    for (int i = 0; i < 5; i++)
    {
        int f2=write(f1, &mipid, sizeof(int));
        if(f2==-1) perror("B: error al escribir la fifo");

        if (llega13)
        {
            i = 6;
        }
        else
        {
            printf("B: pid enviado a fifo \n");
        }
    }

    printf("Fin del proceso B \n");
    close(f1);

    return 0;
}