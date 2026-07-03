#ifndef COMMON_H
#define COMMON_H

#include <sys/types.h>

// Chiavi simboliche per ftok (CLIENT e SERVER usano le stesse)
#define MSG_KEY_ID 1
#define SHM_KEY_ID 2
#define SEM_KEY_ID 3

// Dimensione della memoria condivisa
#define SHM_SIZE 4096

// Messaggio per message queue
struct msgbuf {
    long mtype;         // Tipo del messaggio
    char mtext[256];    // Testo (nome del file)
};

#endif
