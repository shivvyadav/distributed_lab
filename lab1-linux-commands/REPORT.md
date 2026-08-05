# Lab 1 — Understanding Unix/Linux Commands and Process Management

## 1. Title
Understanding Unix/Linux Operating System Commands with File and Process Management

## 2. Objective
To practice basic Unix/Linux commands for file and process management.

## 3. Theory
Unix/Linux is a multiuser, multiprocess operating system. The shell interprets commands that identify the user, manage files and directories, show text content, and control processes. These commands are the basic tools used when working with distributed systems on a Linux host.

### 3.1 User identity
Used to know who is logged in.
- who am i — current user
- id — user and group IDs

### 3.2 Filesystem commands
Used to work with directories and files.
- pwd — current directory
- ls / ls -l — list files (long form shows permissions)
- mkdir / cd / rmdir — create, enter, remove directory
- cp / rm — copy or delete a file

### 3.3 Text file commands
Used to view file content.
- head / tail — start or end of a file
- cat — full file content

### 3.4 Process commands
Used to manage running programs.
- ps — list processes
- kill — stop a process by PID

## 4. Observation
After running the Linux commands, the system showed the current user and groups, listed files with permissions, created and removed directories, displayed file content, and listed running processes. A background process was stopped successfully using kill.

## 5. Conclusion
The lab showed how Linux commands help inspect identity, files, and processes on the system.
