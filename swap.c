#include <stdio.h>
#include <pthread.h>
#include <stdbool.h>

volatile int lock = 0; // Variável compartilhada (0 = destravado) [cite: 225]
int counter = 0;

void* thread_func(void* arg) {
    for(int i = 0; i < 100000; i++) {
        
        bool key = true; // Variável local 
        
        // __sync_lock_test_and_set também pode atuar como um SWAP atômico no GCC.
        // Ele escreve o valor de 'key' em 'lock' e retorna o valor antigo de 'lock'.
        while(key) {
            // Se lock era 1, ele continua 1 e key recebe 1 (continua no loop).
            // Se lock era 0, ele vira 1 e key recebe 0 (sai do loop). 
            key = __sync_lock_test_and_set(&lock, key);
        }
        
        // --- SEÇÃO CRÍTICA --- [cite: 229]
        counter++;
        
        // --- REMAINDER SECTION --- [cite: 231]
        lock = 0; // Libera o lock [cite: 230]
    }
    return NULL;
}

int main() {
    pthread_t t1, t2;
    pthread_create(&t1, NULL, thread_func, NULL);
    pthread_create(&t2, NULL, thread_func, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    
    printf("Contador final (Swap): %d\n", counter);
    return 0;
}