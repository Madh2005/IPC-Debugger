#include <sys/ipc.h>
#include <sys/msg.h>

struct msg {
    long type;
    char text[100];
};

int main() {
    int qid = msgget(1234, 0666 | IPC_CREAT);

    struct msg m = {1, "hello"};

    // Send only, no receive
    msgsnd(qid, &m, sizeof(m.text), 0);

    return 0;
}
