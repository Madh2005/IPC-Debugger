#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>

struct msg {
    long type;
    char text[100];
};

int main() {
    int qid = msgget(1234, 0666 | IPC_CREAT);

    if (fork() == 0) {
        struct msg m;
        msgrcv(qid, &m, sizeof(m.text), 1, 0);
    } else {
        struct msg m = {1, "hello"};
        msgsnd(qid, &m, sizeof(m.text), 0);
    }

    return 0;
}
