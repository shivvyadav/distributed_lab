# Lab 7 — Distributed Election Algorithm

## 1. Title
Implementation of Bully Election Algorithm

## 2. Objective
To implement the Bully algorithm for electing a coordinator among distributed processes.

## 3. Theory
In many distributed systems, one process acts as a coordinator. If that coordinator fails, the remaining processes must elect a new one. The Bully algorithm elects the alive process with the highest process ID as the new coordinator.

### 3.1 Need for election
A coordinator manages shared decisions. When it crashes, other processes must agree on a replacement so the system can continue.

### 3.2 Election message
A process that notices failure sends an ELECTION message to all processes with higher IDs. If a higher process is alive, it replies with OK and takes over the election.

### 3.3 Coordinator announcement
If no higher process replies, the initiating process becomes coordinator and sends a COORDINATOR message to all alive processes.

### 3.4 Bully behavior
Higher-ID processes “bully” lower ones by taking control of the election. Eventually the highest alive process becomes coordinator.

## 4. Observation
After crashing P5 (old coordinator), P2 started an election. Higher processes responded until P4 became coordinator. All alive processes then agreed that P4 was the coordinator.

## 5. Conclusion
The lab showed that the Bully algorithm can elect a new coordinator after failure using process IDs and simple message exchange.
