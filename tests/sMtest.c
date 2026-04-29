#include <sys/shm.h>
#include <unistd.h>

int main() {
    int shmid = shmget(1234, 1024, 0666 | IPC_CREAT);

    if (fork() == 0) {
        char *data = shmat(shmid, NULL, 0);
        data[0] = 'A';
        shmdt(data);
    } else {
        char *data = shmat(shmid, NULL, 0);
        data[0] = 'B';
        shmdt(data);
    }

    return 0;
}
