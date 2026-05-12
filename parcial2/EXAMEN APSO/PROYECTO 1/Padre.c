#include <stdio.h>
#include <stdlib.h>
#include <sys/msg.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

int main() {
    int h1Pid = fork();

    if (h1Pid == 0) {
        execl("Hijo1", "Hijo1", NULL);
        perror("Error en el execl de Hijo2.\n");
    } else if (h1Pid == -1) {
        perror("Error al hacer fork del Hijo1.\n");
    }

    int h2Pid = fork();

    if (h2Pid == 0) {
        execl("Hijo2", "Hijo2", NULL);
        perror("Error en el execl de Hijo2.\n");
    } else if (h2Pid == -1) {
        perror("Error al hacer fork del Hijo2.\n");
    }

    wait(NULL);
    wait(NULL);
}