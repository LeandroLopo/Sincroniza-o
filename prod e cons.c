#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define BUFSZ 5

int buffer[BUFSZ];
int in = 0, out = 0;

sem_t mutex;
sem_t empty; // Vagas disponíveis
sem_t full;  // Itens na fila

void* producer(void* arg) {
    for(int i = 0; i < 10; i++) {
        sem_wait(&empty); // Espera ter espaço vazio [cite: 676]
        sem_wait(&mutex); // Garante exclusão mútua do buffer [cite: 677]
        
        buffer[in] = i;
        printf("Produtor inseriu: %d\n", buffer[in]);
        in = (in + 1) % BUFSZ;
        
        sem_post(&mutex); // Libera o buffer [cite: 678]
        sem_post(&full);  // Sinaliza que há um novo item [cite: 678]
        sleep(1);
    }
    return NULL;
}

void* consumer(void* arg) {
    for(int i = 0; i < 10; i++) {
        sem_wait(&full);  // Espera ter item na fila [cite: 682]
        sem_wait(&mutex); // Garante exclusão mútua [cite: 683]
        
        int item = buffer[out];
        printf("Consumidor removeu: %d\n", item);
        out = (out + 1) % BUFSZ;
        
        sem_post(&mutex); // Libera o buffer [cite: 685]
        sem_post(&empty); // Sinaliza que há um novo espaço [cite: 686]
        sleep(2);
    }
    return NULL;
}

int main() {
    pthread_t prod, cons;
    
    sem_init(&mutex, 0, 1);
    sem_init(&empty, 0, BUFSZ); // Inicializado com N (vazio) [cite: 671]
    sem_init(&full, 0, 0);      // Inicializado com 0 (nenhum item) [cite: 672]
    
    pthread_create(&prod, NULL, producer, NULL);
    pthread_create(&cons, NULL, consumer, NULL);
    
    pthread_join(prod, NULL);
    pthread_join(cons, NULL);
    
    return 0;
}