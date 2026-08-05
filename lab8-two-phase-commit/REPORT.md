# Lab 8 — Two-Phase Commit

## 1. Title
Implementation of Two-Phase Commit Protocol

## 2. Objective
To implement the two-phase commit (2PC) algorithm for distributed transaction agreement.

## 3. Theory
Two-phase commit is used so that all participants in a distributed transaction either commit together or abort together. A coordinator collects votes in the first phase and announces the final decision in the second phase. This preserves atomicity across multiple nodes.

### 3.1 Coordinator and participants
The coordinator controls the protocol. Participants are the processes that hold parts of the transaction and vote YES or NO.

### 3.2 Phase 1 — Prepare
The coordinator asks every participant to prepare. Each participant replies YES if it can commit, or NO if it must abort.

### 3.3 Phase 2 — Decision
If all votes are YES, the coordinator sends COMMIT. If any vote is NO, it sends ABORT. Every participant follows that decision.

### 3.4 Atomicity
2PC ensures that the transaction outcome is the same on all participants, so the distributed system does not end in a partial commit.

## 4. Observation
When all participants voted YES, the coordinator decided COMMIT and all moved to COMMIT. When one participant voted NO, the coordinator decided ABORT and all participants aborted.

## 5. Conclusion
The lab showed that two-phase commit provides atomic commit or abort for distributed transactions.
