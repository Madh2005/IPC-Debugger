#!/bin/bash

clear

echo "======================================"
echo "   IPC DEBUGGER LIVE DEMO START    "
echo "======================================"
sleep 1

echo ""
echo "Step 1: Cleaning old logs..."
rm -f logs/ipc_log.txt
sleep 1

echo ""
echo "Step 2: Compiling test programs..."
cd tests || exit

gcc pipeTest.c -o pipeTest
gcc pipe_bug.c -o pipe_bug
gcc mQ.c -o mQ
gcc mQ_bug.c -o mQ_bug
gcc sMtest.c -o sMtest
gcc sM_bug.c -o sM_bug
sleep 1

echo ""
echo "Step 3: Running NORMAL pipe test..."
LD_PRELOAD=../hooks/hook.so ./pipeTest
sleep 1

echo ""
echo "Step 4: Running BUG pipe test (should trigger warning)..."
LD_PRELOAD=../hooks/hook.so ./pipe_bug
sleep 1

echo ""
echo "Step 5: Running NORMAL message queue test..."
LD_PRELOAD=../hooks/hook.so ./mQ
sleep 1

echo ""
echo "Step 6: Running BUG message queue test (should trigger warning)..."
LD_PRELOAD=../hooks/hook.so ./mQ_bug
sleep 1

echo ""
echo "Step 7: Running NORMAL shared memory test..."
LD_PRELOAD=../hooks/hook.so ./sMtest
sleep 1

echo ""
echo "Step 8: Running BUG shared memory test (race condition)..."
echo "This will run briefly and stop automatically..."
timeout 2 LD_PRELOAD=../hooks/hook.so ./sM_bug
sleep 1

cd ..

echo ""
echo "Logs generated successfully!"
sleep 1

echo ""
echo "Launching GUI..."
sleep 1

cd gui || exit
python3 app.py
