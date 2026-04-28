#include <stdio.h>
#include <pthread.h>

int counter = 0;
pthread_mutex_t mutex;

void* increment_thread(void* arg) {
    for (int i = 0; i < 1000000; i++) {
        pthread_mutex_lock(&mutex); // Trava o mutex [cite: 600, 616]
        counter = counter + 1;      // Seção Crítica protegida [cite: 617]
        pthread_mutex_unlock(&mutex); // Desbloqueia o mutex [cite: 602, 618]
    }
    return NULL;
}

int main() {
    pthread_t t1, t2;
    
    pthread_mutex_init(&mutex, NULL); // Cria o mutex [cite: 597, 598]
    
    pthread_create(&t1, NULL, increment_thread, NULL);
    pthread_create(&t2, NULL, increment_thread, NULL);
    
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    
    printf("Valor final do contador com Mutex: %d\n", counter); // Sempre será 2000000
    return 0;
}