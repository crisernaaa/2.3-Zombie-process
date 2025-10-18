# Zombie Processes Practice - Operating Systems

This project implements exercises on **zombie processes** in Linux, including creation, detection, automatic reaping, and prevention via a reusable library.

---


---

## 📖 Project Parts

### 1️⃣ Zombie Creator (`zombie_creator.c`)
- Creates **N zombie processes** for testing.
- The parent **does not call `wait()`**, leaving children as zombies.
- Usage:

./bin/zombie_creator 5
2️⃣ Zombie Detector (zombie_detector.c)

Scans /proc to find zombie processes.

Shows: PID, PPID, command, and uptime.

Usage:

./bin/zombie_detector

3️⃣ Zombie Reaper (zombie_reaper.c)

Implements 3 reaping strategies:

Explicit waitpid()

SIGCHLD signal handler

Ignore SIGCHLD (kernel auto-reap)

4️⃣ Long-Running Daemon (process_daemon.c)

Proper daemonization (double fork, setsid, close fds).

Spawns "worker" processes every 5 seconds.

Never leaves zombies (uses SIGCHLD).

Logs activity to /tmp/daemon.log.

4️⃣ Long-Running Daemon (process_daemon.c)

Proper daemonization (double fork, setsid, close fds).

Spawns "worker" processes every 5 seconds.

Never leaves zombies (uses SIGCHLD).

Logs activity to /tmp/daemon.log.
