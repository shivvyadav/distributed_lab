# Lab 6 — Lamport’s Timestamp

## 1. Title
Simulation of Clock Synchronization using Lamport’s Logical Clock

## 2. Objective
To implement Lamport’s logical clock algorithm and observe timestamps for internal/local, send, and receive events.

## 3. Theory
In a distributed system, physical clocks may not be perfectly synchronized. Lamport’s logical clock assigns a number to each event so that the happens-before relation is preserved. If event A happens before event B, then the timestamp of A is less than the timestamp of B.

### 3.1 Internal / local event
An internal event (also called a local event) happens inside one process only, with no message. Example: a calculation. Rule: C = C + 1.

### 3.2 Send event
When a process sends a message, it increments its clock and attaches that timestamp to the message. Rule: C = C + 1, then send (message, C).

### 3.3 Receive event
When a process receives a message with timestamp T, it updates its clock so the receive is after both its previous events and the send. Rule: C = max(C, T) + 1.

### 3.4 Happens-before ordering
Lamport clocks do not give total real-time order for concurrent events, but they correctly order causally related events across processes.

## 4. Observation
Events on P1, P2, and P3 received increasing timestamps. After a receive, the receiver’s clock became greater than the message timestamp. Final clocks showed a consistent causal order of send and receive events.

## 5. Conclusion
The lab showed that Lamport’s algorithm can order events in a distributed system without synchronized physical clocks.
