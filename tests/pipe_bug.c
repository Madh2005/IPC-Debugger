#include <unistd.h>

int main() {
    int fd[2];
    pipe(fd);

    // No reader
    write(fd[1], "hello", 5);

    return 0;
}
