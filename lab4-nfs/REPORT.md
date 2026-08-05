# Lab 4 — Distributed File System: NFS Client and Server

## 1. Title
Distributed File System using NFS Client and Server

## 2. Objective
To configure an NFS server, export a shared directory, and mount it on a client.

## 3. Theory
NFS (Network File System) allows a client machine to use files stored on a remote server as if they were local. The server exports a directory, and the client mounts that directory. After mounting, read and write operations on the client path are handled over the network by the NFS server.

### 3.1 Network File System
NFS is a distributed file system used to share folders between computers on a network. The client can open, read, and write remote files without copying them manually.

### 3.2 NFS server
The NFS server makes a local directory available to other machines by exporting it. The list of shared directories is kept in the exports configuration, and the NFS service must be running.

### 3.3 NFS client
The client mounts the exported directory onto a local path. After a successful mount, that path behaves like a normal folder, but the data actually stays on the server.

### 3.4 File sharing
When a file is created or edited on the client mount point, the change is stored on the server. This proves that both machines are using the same shared storage.

## 4. Observation
The server exported the shared directory successfully. After mounting it on the client, a file created on the client appeared in the same directory on the server. This confirmed that both machines were accessing the same shared storage.

## 5. Conclusion
The lab showed that NFS provides a simple way to share files across computers in a distributed system.
