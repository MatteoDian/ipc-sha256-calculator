#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <unistd.h>
#include "common.h"

void stampa_menu() {
    printf("\n==== CLIENT MENU ====\n");
    printf("1. Calcola SHA-256 di un file\n");
    printf("2. Invia comando EXIT al server\n");
    printf("3. Esci dal client\n");
    printf("Scelta: ");
}

void calcola_hash_da_file(const char *filename, key_t msg_key, key_t shm_key, key_t sem_key) {
    int msgid = msgget(msg_key, 0666);
    int shmid = shmget(shm_key, SHM_SIZE, 0666);
    int semid = semget(sem_key, 1, 0666);
    if (msgid < 0 || shmid < 0 || semid < 0) {
        perror("[Client] Errore nella connessione alle risorse IPC");
        return;
    }

    FILE *f = fopen(filename, "r");
    if (!f) {
        perror("[Client] Errore nell'apertura del file");
        return;
    }

    fseek(f, 0, SEEK_END);
    long sz = ftell(f);
    rewind(f);

    if (sz <= 0) {
        printf("[Client] Il file è vuoto.\n");
        fclose(f);
        return;
    }

    char *buf = malloc(sz + 1);
    if (!buf) {
        printf("[Client] Errore di allocazione memoria.\n");
        fclose(f);
        return;
    }

    fread(buf, 1, sz, f);
    buf[sz] = '\0';
    fclose(f);

    // Scrittura nella memoria condivisa
    struct sembuf op_lock = {0, -1, 0}, op_unlock = {0, 1, 0};
    semop(semid, &op_lock, 1);

    char *shared = shmat(shmid, NULL, 0);
    if (shared == (char *)(-1)) {
        perror("[Client] Errore nel collegamento alla memoria condivisa");
        semop(semid, &op_unlock, 1);
        free(buf);
        return;
    }

    strcpy(shared, buf);
    shmdt(shared);
    semop(semid, &op_unlock, 1);
    free(buf);

    // Invio richiesta al server
    struct msgbuf msg;
    msg.mtype = 1;
    strncpy(msg.mtext, filename, sizeof(msg.mtext) - 1);
    msg.mtext[sizeof(msg.mtext) - 1] = '\0';

    if (msgsnd(msgid, &msg, sizeof(msg.mtext), 0) < 0) {
        perror("[Client] Errore nell'invio del messaggio");
        return;
    }

    // Attesa risposta
    struct msgbuf res;
    if (msgrcv(msgid, &res, sizeof(res.mtext), 2, 0) < 0) {
        perror("[Client] Errore nella ricezione del digest");
        return;
    }

    printf("[Client] Digest SHA-256: %s\n", res.mtext);

    // Leggi il contenuto della memoria condivisa (digest già scritto dal server)
    semop(semid, &op_lock, 1);
    shared = shmat(shmid, NULL, 0);
    if (shared != (char *)(-1)) {
        printf("[Client] Contenuto letto dalla memoria condivisa:\n%s\n", shared);
        shmdt(shared);
    } else {
        printf("[Client] Errore nel leggere la memoria condivisa.\n");
    }
    semop(semid, &op_unlock, 1);
}

void invia_exit(key_t msg_key) {
    int msgid = msgget(msg_key, 0666);
    if (msgid < 0) {
        perror("[Client] Errore nella connessione al message queue");
        return;
    }

    struct msgbuf msg;
    msg.mtype = 1;
    strncpy(msg.mtext, "EXIT", sizeof(msg.mtext) - 1);
    msg.mtext[sizeof(msg.mtext) - 1] = '\0';

    if (msgsnd(msgid, &msg, sizeof(msg.mtext), 0) < 0) {
        perror("[Client] Errore nell'invio del messaggio EXIT");
    } else {
        printf("[Client] Messaggio di terminazione inviato al server.\n");
    }
}

int main() {
    key_t msg_key = ftok(".", MSG_KEY_ID);
    key_t shm_key = ftok(".", SHM_KEY_ID);
    key_t sem_key = ftok(".", SEM_KEY_ID);
    if (msg_key < 0 || shm_key < 0 || sem_key < 0) {
        perror("[Client] Errore generazione chiavi IPC");
        exit(1);
    }

    while (1) {
        stampa_menu();

        int scelta;
        if (scanf("%d", &scelta) != 1) {
            printf("[Client] Input non valido. Inserisci un numero.\n");
            while (getchar() != '\n');  // Pulisce il buffer
            continue;
        }
        getchar(); // consuma newline

        if (scelta == 1) {
            char filename[256];
            printf("Inserisci nome del file: ");
            if (!fgets(filename, sizeof(filename), stdin)) {
                printf("[Client] Errore lettura input.\n");
                continue;
            }
            filename[strcspn(filename, "\n")] = '\0';  // rimuove newline
            if (strlen(filename) == 0) {
                printf("[Client] Nome file vuoto. Riprova.\n");
                continue;
            }
            calcola_hash_da_file(filename, msg_key, shm_key, sem_key);
        } else if (scelta == 2) {
            invia_exit(msg_key);
            break;
        } else if (scelta == 3) {
            printf("Uscita dal client.\n");
            break;
        } else {
            printf("Scelta non valida. Riprova.\n");
        }
    }

    return 0;
}
