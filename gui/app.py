import matplotlib
matplotlib.use('Qt5Agg')  # IMPORTANT FIX

import sys
import subprocess
from PyQt5.QtWidgets import *
import networkx as nx
import matplotlib.pyplot as plt


# ---------------- LOG TAB ----------------
def load_logs():
    try:
        with open("../logs/ipc_log.txt", "r") as f:
            return f.read()
    except:
        return "No logs found."


# ---------------- GRAPH FUNCTION ----------------
def build_graph():
    G = nx.DiGraph()

    try:
        with open("../logs/ipc_log.txt", "r") as f:
            logs = f.readlines()
    except:
        print("No logs found")
        return

    pipe_writers = []
    pipe_readers = []

    for log in logs:
        try:
            if "PIPE_WRITE" in log:
                pid = log.split("PID=")[1].split()[0]
                G.add_node(pid)
                pipe_writers.append(pid)

            elif "PIPE_READ" in log:
                pid = log.split("PID=")[1].split()[0]
                G.add_node(pid)
                pipe_readers.append(pid)

            elif "MSG_SEND" in log:
                pid = log.split("PID=")[1].split()[0]
                G.add_node(pid)

            elif "MSG_RECV" in log:
                pid = log.split("PID=")[1].split()[0]
                G.add_node(pid)

            elif "SHM_ATTACH" in log:
                pid = log.split("PID=")[1].split()[0]
                G.add_node(pid)

        except:
            continue  # skip bad lines safely

    # 🔥 Connect writers to readers (basic assumption)
    for w, r in zip(pipe_writers, pipe_readers):
        G.add_edge(w, r)

    if len(G.nodes) == 0:
        print("No data to display")
        return

    nx.draw(G, with_labels=True)
    plt.show()


# ---------------- GUI ----------------
app = QApplication(sys.argv)

tabs = QTabWidget()

# ---------- LOG TAB ----------
log_tab = QWidget()
layout1 = QVBoxLayout()

log_text = QTextEdit()
log_btn = QPushButton("Load Logs")

def show_logs():
    log_text.setText(load_logs())

log_btn.clicked.connect(show_logs)

layout1.addWidget(log_text)
layout1.addWidget(log_btn)
log_tab.setLayout(layout1)

tabs.addTab(log_tab, "Logs")


# ---------- GRAPH TAB ----------
graph_tab = QWidget()
layout2 = QVBoxLayout()

graph_btn = QPushButton("Show Graph")
graph_btn.clicked.connect(build_graph)

layout2.addWidget(graph_btn)
graph_tab.setLayout(layout2)

tabs.addTab(graph_tab, "Visualization")


# ---------- DEBUG TAB ----------
debug_tab = QWidget()
layout3 = QVBoxLayout()

debug_text = QTextEdit()
debug_btn = QPushButton("Run Debug Analysis")

def run_debug():
    result = subprocess.getoutput("python3 ../backend/analyzer.py")
    debug_text.setText(result)

debug_btn.clicked.connect(run_debug)

layout3.addWidget(debug_text)
layout3.addWidget(debug_btn)
debug_tab.setLayout(layout3)

tabs.addTab(debug_tab, "Debug")


# ---------- MAIN WINDOW ----------
window = QMainWindow()
window.setWindowTitle("IPC Debugger")
window.setCentralWidget(tabs)

window.resize(600, 400)
window.show()

sys.exit(app.exec_())
