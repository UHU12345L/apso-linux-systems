#include <stdio.h>
#include <stdlib.h>
#include <sys/msg.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

struct msg {
    long type;
    int pid;
};

int main() {
    printf("Hola, soy el hijo Hijo1 y mi PID es %d.\n", getpid());

    int rPipe = dup(2);
    close(2);
    open("/dev/tty", O_WRONLY);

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

    if (msgrcv(queueId, (struct msgbuf*)&msg, sizeof(msg) - sizeof(long), 1, 0) == -1) {
        perror("Error leyendo el dato de la cola en Hijo1.\n");
        exit(-1);
    }

    int h2Pid = msg.pid;

    printf("Leido PID del hijo2: %d\n", h2Pid);

    int values;

    if (read(rPipe, &values, sizeof(values)) == -1) {
        perror("Error al leer los valores en Hijo1.\n");
        exit(-1);
    }

    int value;
    for (int i = 0; i < values; i++) {
        if (read(rPipe, &value, sizeof(value)) == -1) {
            perror("Error al leer un valor en Hijo1.\n");
            exit(-1);
        }

        printf("Leido valor de la pipe: %d\n", value);
    }
}