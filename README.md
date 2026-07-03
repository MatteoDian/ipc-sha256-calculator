# IPC Client-Server SHA-256 Calculator 🖥️🔒

A concurrent **Client-Server system** implemented in C for Linux environments that calculates the **SHA-256 cryptographic hash** of text files. This project relies exclusively on **System V Inter-Process Communication (IPC)** primitives for synchronization and data transfer, avoiding network sockets or standard pipes.

This project was developed for the *Operating Systems* course.

## 👥 Authors
* **Matteo Dian** - [MatteoDian](https://github.com/MatteoDian)
* **Luca Belloni**

## 🛠️ System Architecture & IPC Workflow
The application splits the workload between two distinct operational processes:

1. **Client (`client.c`):** Presents an interactive CLI menu to the user. It reads the requested local file, writes its contents into the Shared Memory segment, handles synchronization via Semaphores, and sends the filename/request to the Server using a Message Queue.
2. **Server (`server.c`):** Actively listens for incoming messages. Upon receiving a request, it `fork()`s a child process to handle the task concurrently. The child detaches and reads the Shared Memory, computes the SHA-256 digest using the OpenSSL library, appends the operation metadata to `log.txt`, and returns the final hash back via the Message Queue.

### IPC Components Used:
* **Message Queues (`msgget`, `msgsnd`, `msgrcv`):** Used to pass structured request/response coordination tokens between client and server.
* **Shared Memory (`shmget`, `shmat`):** Acts as the high-speed data plane to pass raw file contents from the client to the server.
* **Semaphores (`semget`, `semop`):** Ensures mutual exclusion and prevents race conditions when accessing the shared memory boundaries.

---

## 📦 Project Structure
* `client.c` → Interactive client logic and data staging.
* `server.c` → Multi-process daemon that calculates hashes and handles clean shutdowns.
* `common.h` → Shared structural primitives, IPC protocol keys, and constants.
* `Makefile` → Automation script to compile files and purge build artifacts.
* `reset.sh` → Recovery utility shell script to manually flush hanging IPC resources from the kernel.
* `log.txt` → Server runtime ledger tracking processed files, timestamps, and hashes.
* `RelazioneProgettoSO.pdf` → Detailed academic project documentation (Italian).

---

## 🚀 Getting Started

### Prerequisites
The project requires the **OpenSSL** development libraries for the cryptographic structures. Install them on Ubuntu/Debian-based systems using:

```bash
sudo apt update
sudo apt install gcc libssl-dev
