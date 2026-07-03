# IPC Client-Server SHA-256 Calculator 🖥️🔒

[cite_start]A concurrent **Client-Server system** implemented in C for Linux environments that calculates the **SHA-256 cryptographic hash** of text files[cite: 154]. [cite_start]This project relies exclusively on **System V Inter-Process Communication (IPC)** primitives for synchronization and data transfer, avoiding network sockets or standard pipes[cite: 154, 155].

[cite_start]This project was developed for the *Operating Systems* course[cite: 151].

## 👥 Authors
* **Matteo Dian** - [MatteoDian](https://github.com/MatteoDian)
* **Luca Belloni**

## 🛠️ System Architecture & IPC Workflow
[cite_start]The application splits the workload between two distinct operational processes[cite: 154]:

1. [cite_start]**Client (`client.c`):** Presents an interactive CLI menu to the user[cite: 166]. [cite_start]It reads the requested local file, writes its contents into the Shared Memory segment, handles synchronization via Semaphores, and sends the filename/request to the Server using a Message Queue[cite: 157, 167].
2. [cite_start]**Server (`server.c`):** Actively listens for incoming messages[cite: 165]. [cite_start]Upon receiving a request, it `fork()`s a child process to handle the task concurrently[cite: 158]. [cite_start]The child detaches and reads the Shared Memory, computes the SHA-256 digest using the OpenSSL library, appends the operation metadata to `log.txt`, and returns the final hash back via the Message Queue[cite: 158, 163, 168].

### IPC Components Used:
* [cite_start]**Message Queues (`msgget`, `msgsnd`, `msgrcv`):** Used to pass structured request/response coordination tokens between client and server[cite: 154].
* [cite_start]**Shared Memory (`shmget`, `shmat`):** Acts as the high-speed data plane to pass raw file contents from the client to the server[cite: 154].
* [cite_start]**Semaphores (`semget`, `semop`):** Ensures mutual exclusion and prevents race conditions when accessing the shared memory boundaries[cite: 154, 172].

---

## 📦 Project Structure
* [cite_start]`client.c` → Interactive client logic and data staging[cite: 157].
* [cite_start]`server.c` → Multi-process daemon that calculates hashes and handles clean shutdowns[cite: 158].
* [cite_start]`common.h` → Shared structural primitives, IPC protocol keys, and constants[cite: 159].
* [cite_start]`Makefile` → Automation script to compile files and purge build artifacts.
* [cite_start]`reset.sh` → Recovery utility shell script to manually flush hanging IPC resources from the kernel[cite: 161].
* [cite_start]`log.txt` → Server runtime ledger tracking processed files, timestamps, and hashes[cite: 163].
* `RelazioneProgettoSO.pdf` → Detailed academic project documentation (Italian).

---

## 🚀 Getting Started

### Prerequisites
The project requires the **OpenSSL** development libraries for the cryptographic structures. Install them on Ubuntu/Debian-based systems using:

```bash
sudo apt update
sudo apt install gcc libssl-dev
