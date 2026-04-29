#include <unistd.h>
#include <stdio.h>

int main() {
    int fd[2];
    pipe(fd);

    char buffer[100];

    if (fork() == 0) {
        // child reads
        close(fd[1]);
        read(fd[0], buffer, sizeof(buffer));
        printf("Child received: %s\n", buffer);
    } else {
        // parent writes
        close(fd[0]);
        write(fd[1], "hello", 5);
    }

    return 0;
}
