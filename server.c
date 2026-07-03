#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <sys/wait.h>
#include <openssl/sha.h>
#include "common.h"

void digest_file(const char *data, size_t len, unsigned char *hash) {
    SHA256_CTX ctx;
    SHA256_Init(&ctx);
    SHA256_Update(&ctx, data, len);
    SHA256_Final(hash, &ctx);
}

void log_to_file(const char *filename, const char *hash) {
    FILE *log = fopen("log.txt", "a");
    if (!log) return;

    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    char timestr[64];
    strftime(timestr, sizeof(timestr), "%Y-%m-%d %H:%M:%S", t);

    fprintf(log, "[%s] File: %s | SHA-256: %s\n", timestr, filename, hash);
    fclose(log);
}

int main() {
    key_t msg_key = ftok(".", MSG_KEY_ID);
    key_t shm_key = ftok(".", SHM_KEY_ID);
    key_t sem_key = ftok(".", SEM_KEY_ID);
    if (msg_key < 0 || shm_key < 0 || sem_key < 0) {
        perror("ftok");
        exit(1);
    }

    int msgid = msgget(msg_key, IPC_CREAT | 0666);
    int shmid = shmget(shm_key, SHM_SIZE, IPC_CREAT | 0666);
    int semid = semget(sem_key, 1, IPC_CREAT | 0666);
    if (msgid < 0 || shmid < 0 || semid < 0) {
        perror("IPC init failed");
        exit(1);
    }

    semctl(semid, 0, SETVAL, 1);
    struct sembuf op_lock = {0, -1, 0}, op_unlock = {0, 1, 0};
    struct msgbuf msg;

    printf("[Server] In attesa di richieste...\n");

    while (1) {
        if (msgrcv(msgid, &msg, sizeof(msg.mtext), 1, 0) < 0) {
            perror("msgrcv");
            continue;
        }

        if (strcmp(msg.mtext, "EXIT") == 0) {
            printf("[Server] Ricevuto comando di terminazione.\n");
            msgctl(msgid, IPC_RMID, NULL);
            shmctl(shmid, IPC_RMID, NULL);
            semctl(semid, 0, IPC_RMID);
            printf("[Server] Risorse IPC rimosse. Chiusura...\n");
            exit(0);
        }

        // Crea un processo figlio per gestire la richiesta
        pid_t pid = fork();
        if (pid < 0) {
            perror("fork");
            continue;
        }

        if (pid == 0) {  // processo figlio
            printf("[Server] Ricevuto richiesta per '%s'\n", msg.mtext);

            semop(semid, &op_lock, 1);
            char *shared = shmat(shmid, NULL, 0);
            if (shared == (char *)(-1)) {
                perror("shmat");
                semop(semid, &op_unlock, 1);
                exit(1);
            }

            printf("[Server] Contenuto ricevuto:\n%s\n", shared);

            unsigned char hash[SHA256_DIGEST_LENGTH];
            digest_file(shared, strlen(shared), hash);
            shmdt(shared);
            semop(semid, &op_unlock, 1);

            char hex_hash[SHA256_DIGEST_LENGTH * 2 + 1];
            for (int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
                sprintf(&hex_hash[i * 2], "%02x", hash[i]);
            }

            printf("[Server] SHA-256 calcolato: %s\n", hex_hash);
            log_to_file(msg.mtext, hex_hash);

            // Invia il digest al client
            struct msgbuf res;
            res.mtype = 2;
            strncpy(res.mtext, hex_hash, sizeof(res.mtext) - 1);
            res.mtext[sizeof(res.mtext) - 1] = '\0';
            msgsnd(msgid, &res, sizeof(res.mtext), 0);

            printf("[Server] Digest scritto nella memoria condivisa.\n");
            printf("[Server] Risposta inviata al client.\n");

            exit(0);  // termina il figlio
        } else {
            // il padre continua ad ascoltare senza attendere il figlio
            // (evitiamo zombie con waitpid se necessario)
            signal(SIGCHLD, SIG_IGN);
        }

        printf("[Server] In attesa di richieste...\n");
    }

    return 0;
}
