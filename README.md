# 5G Network Channel Allocation Simulation (C)

Discrete-time simulation of **non-preemptive FIFO priority** channel allocation for a 5G network in standard C, built with custom linked-list queues.

## Overview

- **Scheduling policy:** Non-preemptive FIFO priority allocation — once a request is assigned to a channel, it runs until its duration reaches zero without interruption. Waiting requests are dispatched strictly in `High → Medium → Low` queue order, and FIFO within each priority level.
- **Channels:** `8` shared channels (`MAX_CHANNELS`)
- **Simulation window:** `12` discrete ticks (`SIM_TICKS`)
- **Priority queues:**
  - Priority 1 (`High`): `Emergency`
  - Priority 2 (`Medium`): `Voice`, `Video`
  - Priority 3 (`Low`): `Data`, `IoT`
- **Per-tick lifecycle:** Enqueue sample arrivals → decrement remaining durations and release completed channels → allocate free channels in non-preemptive `High → Medium → Low` FIFO order → print queue and channel status tables.
- **Memory management:** Frees dispatched request nodes on allocation and drains any remaining queued nodes on exit.

## Tech Stack

- Standard C (`stdio.h`, `stdlib.h`, `string.h`, `time.h`) — zero external dependencies.

## Compile & Run

```bash
gcc channel_allocator.c -o channel_allocator
./channel_allocator
```

On Windows (PowerShell):

```powershell
gcc channel_allocator.c -o channel_allocator.exe
.\channel_allocator.exe
```
