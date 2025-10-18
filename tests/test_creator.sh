#!/bin/bash
# ================================
# Test 1: Create and Verify Zombies
# ================================

echo "[TEST 1] Starting zombie_creator..."
./zombie_creator 10 &
CREATOR_PID=$!

sleep 2

echo "[TEST 1] Running zombie_detector..."
./zombie_detector

echo "[TEST 1] Killing zombie_creator..."
kill $CREATOR_PID
sleep 1

echo "[TEST 1] Verifying cleanup..."
ps aux | grep defunct | grep -v grep || echo "✅ No zombies remain."
