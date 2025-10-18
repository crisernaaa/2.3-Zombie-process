#!/bin/bash
# ================================
# Test 2: Reaping Strategies
# ================================

for strategy in 1 2 3; do
    echo
    echo "=== Testing Strategy $strategy ==="
    ./zombie_reaper $strategy
    echo "[Verification] Checking for defunct processes..."
    if ps aux | grep defunct | grep -v grep > /dev/null; then
        echo "❌ Zombies detected after strategy $strategy!"
    else
        echo "✅ No zombies found for strategy $strategy!"
    fi
    echo "----------------------------------"
done
