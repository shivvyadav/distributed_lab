# Lab 5 — Hadoop Distributed File System (HDFS)

## 1. Title
Implementation of Hadoop Distributed File System (HDFS)

## 2. Objective
To implement the basic behavior of HDFS file operations in C++ and demonstrate directory creation, upload, listing, reading, download, and deletion.

## 3. Theory
HDFS is the storage layer of Hadoop. It stores large files by splitting them into blocks and placing those blocks on different machines called DataNodes. A NameNode keeps the metadata about files and block locations. Replication of blocks provides fault tolerance in a distributed cluster.

### 3.1 HDFS architecture
NameNode manages the file system namespace. DataNodes store the actual data blocks and send heartbeats to the NameNode.

### 3.2 Blocks and replication
Files are divided into fixed-size blocks. Each block is usually replicated on multiple DataNodes so data remains available if one node fails.

### 3.3 Client operations
Clients use HDFS commands to create directories, upload files, list contents, download files, and delete files. The client talks to the NameNode for metadata and to DataNodes for block data.

### 3.4 HDFS vs NFS
NFS shares a directory from one server as a local mount. HDFS is designed for large-scale distributed storage across many nodes and is suited for big data processing.

## 4. Observation
The program accepted the directory, filename, file content, and download filename from the user. A local file was uploaded into the HDFS model, listed, read, downloaded as a real local copy, and deleted. The status displayed the NameNode, DataNode, and stored file count during the demonstration.

## 5. Conclusion
The lab showed that HDFS provides distributed file storage with simple command-line operations for managing large-scale data.
