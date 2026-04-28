#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define N 5 // Número de filósofos

sem_t chopstick[N]; // Um semáforo para cada garfo 

void* philosopher(void* num) {
    int id = *((int*)num);
    
    // Identifica os garfos adjacentes
    int first_fork = id;
    int second_fork = (id + 1) % N;
    
    // Solução do Slide: Pegar o garfo de menor ID primeiro 
    // Isso garante que o último filósofo pegue o da direita primeiro [cite: 743]
    if (first_fork > second_fork) {
        int temp = first_fork;
        first_fork = second_fork;
        second_fork = temp;
    }

    for (int i = 0; i < 3; i++) {
        printf("Filósofo %d está pensando...\n", id); [cite: 701]
        sleep(1);
        
        // Pega os garfos na ordem correta
        sem_wait(&chopstick[first_fork]); 
        sem_wait(&chopstick[second_fork]); 
        
        printf("Filósofo %d está COMENDO! (Garfos %d e %d)\n", id, first_fork, second_fork); [cite: 703]
        sleep(2);
        
        // Devolve os garfos [cite: 704, 705]
        sem_post(&chopstick[second_fork]);
        sem_post(&chopstick[first_fork]);
    }
    return NULL;
}

int main() {
    pthread_t philo[N];
    int ids[N];
    
    // Inicializa todos os garfos (tamanho 1, pois só um usa por vez)
    for (int i = 0; i < N; i++) {
        sem_init(&chopstick[i], 0, 1);
    }
    
    // Cria as threads
    for (int i = 0; i < N; i++) {
        ids[i] = i;
        pthread_create(&philo[i], NULL, philosopher, &ids[i]);
    }
    
    // Espera finalizar
    for (int i = 0; i < N; i++) {
        pthread_join(philo[i], NULL);
    }
    
    return 0;
}