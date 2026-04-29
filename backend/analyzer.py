import os

LOG_FILE = "../logs/ipc_log.txt"


def read_logs():
    if not os.path.exists(LOG_FILE):
        print("No log file found.")
        return []

    with open(LOG_FILE, "r") as f:
        return f.readlines()


logs = read_logs()

print("\n--- ANALYSIS ---\n")

if not logs:
    print("No logs to analyze.")
    exit()



total_write = 0
total_read = 0

for log in logs:
    if "PIPE_WRITE" in log:
        try:
            size = int(log.split("SIZE=")[1].strip())
            total_write += size
        except:
            pass

    elif "PIPE_READ" in log:
        try:
            size = int(log.split("ACTUAL=")[1].strip())
            total_read += size
        except:
            pass

if total_write > total_read:
    print(f"DEBUG: Pipe has {total_write - total_read} bytes not read")
elif total_write == total_read:
    print("Pipe communication is balanced")
else:
    print("⚠ DEBUG: More data read than written (unexpected)")


msg_sent = {}
msg_recv = {}

for log in logs:
    if "MSG_SEND" in log:
        try:
            qid = log.split("QID=")[1].split()[0]
            msg_sent[qid] = msg_sent.get(qid, 0) + 1
        except:
            pass

    elif "MSG_RECV" in log:
        try:
            qid = log.split("QID=")[1].split()[0]
            msg_recv[qid] = msg_recv.get(qid, 0) + 1
        except:
            pass

for qid in msg_sent:
    sent = msg_sent[qid]
    recv = msg_recv.get(qid, 0)

    if sent > recv:
        print(f"DEBUG: Queue {qid} has {sent - recv} pending messages")
    else:
        print(f"Queue {qid} is balanced")

shm_access = {}

for log in logs:
    if "SHM_ATTACH" in log:
        try:
            pid = log.split("PID=")[1].split()[0]
            shmid = log.split("SHMID=")[1].strip()

            if shmid not in shm_access:
                shm_access[shmid] = set()

            shm_access[shmid].add(pid)
        except:
            pass

for shmid, pids in shm_access.items():
    if len(pids) > 1:
        print(f"DEBUG: SHM {shmid} accessed by multiple processes → possible race condition")
    else:
        print(f"SHM {shmid} used safely by one process")

print("\n--- END OF ANALYSIS ---\n")
