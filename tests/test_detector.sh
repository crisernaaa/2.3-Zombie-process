#!/bin/bash
# ================================
# Test 4: Zombie Prevention Library
# ================================

echo "[TEST 4] Compiling test_lib..."
gcc -o test_lib ../src/test_lib.c -L.. -lzombie
if [ $? -ne 0 ]; then
    echo "❌ Compilation failed!"
    exit 1
fi

echo "[TEST 4] Running test_lib..."
./test_lib

echo "[TEST 4] Checking for zombies..."
if ps aux | grep defunct | grep -v grep > /dev/null; then
    echo "❌ Zombies detected!"
else
    echo "✅ No zombies detected!"
fi
