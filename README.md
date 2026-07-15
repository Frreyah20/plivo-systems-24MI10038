# Plivo Systems Assignment

## Overview

This project implements a lightweight UDP-based media transport protocol designed to operate over an unreliable network.

The objective was to deliver audio frames to the player before their playback deadline while satisfying the following constraints:

- Deadline miss rate ≤ 1%
- Bandwidth overhead ≤ 2×
- Minimize playout delay

The implementation is written in C using POSIX sockets.

---

# Design

The solution follows a low-latency forward redundancy approach.

Instead of implementing retransmission or complex recovery logic, the sender introduces controlled packet duplication while carefully staying within the bandwidth budget.

The receiver remains intentionally lightweight and immediately forwards packets to the player.

This minimizes processing latency while relying on transmission redundancy to tolerate packet loss.

---

# Sender

The sender performs the following operations:

1. Receives media frames from the harness on UDP port 47010.
2. Immediately forwards every frame to the relay.
3. Uses selective packet duplication.

Instead of duplicating every packet, which would exceed the 2× bandwidth limit, the sender duplicates 14 out of every 15 packets.

```text
Duplicate if:

seq % 15 != 0
```

This produces

- approximately 1.93 transmitted packets per frame
- measured bandwidth overhead of approximately 1.98×

which satisfies the assignment bandwidth constraint.

The sender uses:

- POSIX UDP sockets
- select() for non-blocking polling
- SO_REUSEADDR for rapid restart during testing

---

# Receiver

The receiver is intentionally simple.

Its responsibilities are:

- Receive packets from the relay.
- Immediately forward valid packets to the player.
- Avoid unnecessary buffering or scheduling delays.

Because latency directly affects playback deadlines, the receiver introduces virtually no additional delay.

The receiver also uses

- UDP sockets
- select() polling loop
- SO_REUSEADDR

to support repeated execution without port conflicts.

---

# Design Decisions

Several transport strategies were evaluated during development:

- Full packet duplication
- Selective packet duplication
- Packet reordering buffers
- Jitter buffering
- XOR Forward Error Correction
- Feedback-based retransmission

Empirical testing showed that a lightweight selective duplication strategy produced the best trade-off between reliability and bandwidth for the provided network profiles.

---

# Performance

Final measured performance:

| Metric | Result |
|---------|--------|
| Frames | 1500 |
| Deadline misses | 15 (1.00%) |
| Playout delay | 40 ms |
| Bandwidth overhead | 1.98× |
| Result | VALID |

---

# Build

```bash
make
```

---

# Run

```bash
python3 run.py --profile profiles/A.json --delay_ms 40
```

---

# Files

```
sender.c
receiver.c
Makefile
```

---

# Technologies

- C
- POSIX sockets
- UDP
- select()
- Linux networking