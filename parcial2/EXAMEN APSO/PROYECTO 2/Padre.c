#include <stdio.h>
#include <stdlib.h>
#include <sys/msg.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <signal.h>

struct msg {
    long type;
    int pid;
};

int main() {
    int pipeInfo[2];

    if (pipe(pipeInfo) == -1) {
        perror("Error al crear la pipe en Padre.\n");
        exit(-1);
    }

    int h1Pid = fork();

    if (h1Pid == 0) {
        close(2);
        dup(pipeInfo[0]);

        execl("Hijo1", "Hijo1", NULL);
        perror("Error en el execl de Hijo2.\n");
        exit(-1);
    } else if (h1Pid == -1) {
        perror("Error al hacer fork del Hijo1.\n");
        exit(-1);
    }

    int h2Pid = fork();

    if (h2Pid == 0) {
        close(2);
        dup(pipeInfo[1]);

        execl("Hijo2", "Hijo2", NULL);
        perror("Error en el execl de Hijo2.\n");
        exit(-1);
    } else if (h2Pid == -1) {
        perror("Error al hacer fork del Hijo2.\n");
        exit(-1);
    }

    sleep(1);

    close(pipeInfo[0]);
    close(pipeInfo[1]);

    key_t queueK;
    int queueId;
    struct msg msg;

    queueK = ftok("./Makefile", 10);
    if (queueK == -1) {
        perror("Error al crear la llave para la cola en Padre.\n");
        exit(-1);
    }

    queueId = msgget(queueK, IPC_CREAT | 0666);
    if (queueId == -1) {
        perror("Error al crear la cola en Padre.\n");
        exit(-1);
    }

    msg.type = 1;
    msg.pid = h2Pid;
    if (msgsnd(queueId, (struct msgbuf*)&msg, sizeof(msg) - sizeof(long), 0) == -1) {
        perror("Error enviando el dato a Hijo1.\n");
        exit(-1);
    }

    msg.type = 2;
    msg.pid = h1Pid;
    if (msgsnd(queueId, (struct msgbuf*)&msg, sizeof(msg) - sizeof(long), 0) == -1) {
        perror("Error enviando el dato a Hijo2.\n");
        exit(-1);
    }

    wait(NULL);
    wait(NULL);
}