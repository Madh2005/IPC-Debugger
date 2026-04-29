#define _GNU_SOURCE
#include <stdio.h>
#include <dlfcn.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/msg.h>
#include <sys/shm.h>
#include <time.h>

FILE *log_file = NULL;


// ---------------- INIT LOG ----------------
void init_log() {
    if (!log_file) {
        log_file = fopen("../logs/ipc_log.txt", "a");
    }
}


// ---------------- TIMESTAMP ----------------
void log_time() {
    time_t now = time(NULL);
    fprintf(log_file, "[%ld] ", now);
}


// ---------------- PIPE WRITE ----------------
ssize_t write(int fd, const void *buf, size_t count) {
    static ssize_t (*real_write)(int, const void*, size_t) = NULL;

    if (!real_write)
        real_write = dlsym(RTLD_NEXT, "write");

    ssize_t result = real_write(fd, buf, count);

    init_log();
    log_time();

    fprintf(log_file,
        "PIPE_WRITE PID=%d FD=%d SIZE=%ld\n",
        getpid(), fd, result);

    fflush(log_file);

    return result;
}


// ---------------- PIPE READ ----------------
ssize_t read(int fd, void *buf, size_t count) {
    static ssize_t (*real_read)(int, void*, size_t) = NULL;

    if (!real_read)
        real_read = dlsym(RTLD_NEXT, "read");

    ssize_t result = real_read(fd, buf, count);

    init_log();
    log_time();

    fprintf(log_file,
        "PIPE_READ PID=%d FD=%d REQUEST=%ld ACTUAL=%ld\n",
        getpid(), fd, count, result);

    fflush(log_file);

    return result;
}


// ---------------- MESSAGE SEND ----------------
int msgsnd(int msqid, const void *msgp, size_t msgsz, int msgflg) {
    static int (*real_msgsnd)(int, const void*, size_t, int) = NULL;

    if (!real_msgsnd)
        real_msgsnd = dlsym(RTLD_NEXT, "msgsnd");

    int result = real_msgsnd(msqid, msgp, msgsz, msgflg);

    init_log();
    log_time();

    fprintf(log_file,
        "MSG_SEND PID=%d QID=%d SIZE=%ld\n",
        getpid(), msqid, msgsz);

    fflush(log_file);

    return result;
}


// ---------------- MESSAGE RECEIVE ----------------
ssize_t msgrcv(int msqid, void *msgp, size_t msgsz, long msgtyp, int msgflg) {
    static ssize_t (*real_msgrcv)(int, void*, size_t, long, int) = NULL;

    if (!real_msgrcv)
        real_msgrcv = dlsym(RTLD_NEXT, "msgrcv");

    ssize_t result = real_msgrcv(msqid, msgp, msgsz, msgtyp, msgflg);

    init_log();
    log_time();

    fprintf(log_file,
        "MSG_RECV PID=%d QID=%d SIZE=%ld\n",
        getpid(), msqid, result);

    fflush(log_file);

    return result;
}


// ---------------- SHARED MEMORY ATTACH ----------------
void* shmat(int shmid, const void *shmaddr, int shmflg) {
    static void* (*real_shmat)(int, const void*, int) = NULL;

    if (!real_shmat)
        real_shmat = dlsym(RTLD_NEXT, "shmat");

    void *result = real_shmat(shmid, shmaddr, shmflg);

    init_log();
    log_time();

    fprintf(log_file,
        "SHM_ATTACH PID=%d SHMID=%d\n",
        getpid(), shmid);

    fflush(log_file);

    return result;
}


// ---------------- SHARED MEMORY DETACH ----------------
int shmdt(const void *shmaddr) {
    static int (*real_shmdt)(const void*) = NULL;

    if (!real_shmdt)
        real_shmdt = dlsym(RTLD_NEXT, "shmdt");

    int result = real_shmdt(shmaddr);

    init_log();
    log_time();

    fprintf(log_file,
        "SHM_DETACH PID=%d\n",
        getpid());

    fflush(log_file);

    return result;
}
