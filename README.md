# Progetto di Sistemi Operativi – Opzione 1

## Descrizione

Questo progetto implementa un sistema **client-server** per il calcolo dell’hash **SHA-256** del contenuto di un file di testo.

Il client invia il contenuto di un file al server. Il server legge i dati dalla **memoria condivisa**, calcola l’hash e invia la risposta al client tramite **code di messaggi**.

L’intero sistema si basa esclusivamente su meccanismi **IPC System V**:
- **Code di messaggi** per lo scambio delle richieste e delle risposte.
- **Memoria condivisa** per trasferire il contenuto del file.
- **Semafori** per sincronizzare l’accesso alla memoria condivisa.

Il server registra inoltre ogni operazione nel file `log.txt`.

---

## Struttura dei file

- `client.c` → implementa il lato client, presenta un menu interattivo e gestisce l’invio/ricezione dei dati.
- `server.c` → riceve le richieste, calcola l’hash SHA-256 e invia la risposta.
- `common.h` → contiene definizioni condivise: chiavi IPC, buffer, semafori, strutture.
- `Makefile` → compila i file sorgente ed esegue la pulizia con `make clean`.
- `reset.sh` → (opzionale) rimuove manualmente le risorse IPC residue.
- `log.txt` → viene creato dal server per registrare operazioni e hash calcolati.
- `README.md` → questo file.
- `Relazione_Progetto_SO.pdf` → documento descrittivo del progetto.
- `matricole.txt` → contiene i nomi e le matricole dei membri del gruppo.

---

## Requisiti

Per compilare il progetto è necessario avere installate le librerie **OpenSSL**:

```bash
sudo apt update
sudo apt install gcc libssl-dev
