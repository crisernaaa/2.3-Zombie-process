#!/bin/bash
# ================================
# Test 3: Daemon Zombie Prevention
# ================================

echo "[TEST 3] Starting process_daemon..."
./process_daemon &

sleep 60

echo "[TEST 3] Checking for zombies..."
if ps aux | grep defunct | grep -v grep > /dev/null; then
    echo "❌ Zombies detected while daemon running!"
else
    echo "✅ No zombies found during daemon operation!"
fi

echo "[TEST 3] Killing daemon..."
killall process_daemon
sleep 1

echo "[TEST 3] Done."
