#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <pthread.h>
#include <sys/ipc.h>
#include <sys/msg.h>

int contador = 0;
int llega12 = 0;

void *h1()
{
	int i;
	for (i = 0; i < 4; i++)
	{
		printf("Iteración del hilo nº %d\n", i + 1);
		sleep(2);
	}
}

void R12() { llega12 = 1; }

int main()
{

	int pidB;
	pthread_t vh1;
	signal(12, R12);
	printf("PA: mi pid es %d\n", getpid());

	if (mkfifo("fifoBC", 0660) == -1)
		perror("Error A: crear fifo");

	// Lanza el proceso B
	pidB = fork();
	if (pidB == 0)
	{
		execl("B", "B", NULL);
		perror("Error de execl");
		exit(-1);
	}
	else if (pidB == -1)
		perror("Error de fork para B");

	pthread_create(&vh1, NULL, &h1, NULL);

	if (!llega12)
		pause();
	printf("PA: Comunicación finalizada\n");

	pthread_join(vh1, NULL);

	wait(NULL);

	printf("PA: Fin \n");

	if (unlink("fifoBC") == -1)
		perror("Error A: borrar fifo");

	return 0;
}

