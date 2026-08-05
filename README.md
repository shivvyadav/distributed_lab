# Distributed Systems Labs

Run labs **1 → 9** in order. Each folder has source code and `REPORT.md`.

**Need:** `gcc`, `g++`, and `javac` / `java` (JDK)

---

### Lab 1 — Linux Commands
```bash
cd lab1-linux-commands
chmod +x linux_commands_lab.sh
./linux_commands_lab.sh
```

### Lab 2 — Echo Client–Server (Sockets)
```bash
cd lab2-echo-client-server
gcc -o server server.c
gcc -o client client.c
./server 8089                 # terminal 1
./client 127.0.0.1 Hello 8089 # terminal 2
```

### Lab 3 — RMI (Add Two Numbers)
```bash
cd lab3-rmi
javac *.java
java AdditionServer   # terminal 1
java AdditionClient   # terminal 2, then enter two numbers
```

### Lab 4 — NFS
```bash
cd lab4-nfs
chmod +x nfs_lab.sh
./nfs_lab.sh
```
The interactive script demonstrates a real NFS server and client on one Mac.

### Lab 5 — HDFS
```bash
cd lab5-hdfs
g++ -o hdfs hdfs.cpp
./hdfs
```

### Lab 6 — Lamport Timestamp
```bash
cd lab6-lamport
g++ -o lamport lamport.cpp
./lamport
```

### Lab 7 — Bully Election
```bash
cd lab7-election
g++ -o bully_election bully_election.cpp
./bully_election
```

### Lab 8 — Two-Phase Commit
```bash
cd lab8-two-phase-commit
g++ -o two_phase_commit two_phase_commit.cpp
./two_phase_commit
```

### Lab 9 — Byzantine Generals
```bash
cd lab9-byzantine
g++ -o byzantine byzantine.cpp
./byzantine
```
