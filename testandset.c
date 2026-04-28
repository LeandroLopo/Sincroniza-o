#include <stdio.h>
#include <pthread.h>
#include <stdbool.h>

volatile int lock = 0; // 0 = destravado, 1 = travado
int counter = 0;

// O compilador GCC possui funções embutidas (built-ins) que acionam 
// as instruções atômicas reais do processador.
// Aqui usamos __sync_lock_test_and_set para simular o comportamento do hardware.

void* thread_func(void* arg) {
    for(int i = 0; i < 100000; i++) {
        
        // Fica em loop (busy wait) enquanto a instrução atômica retornar 1 (travado)
        while(__sync_lock_test_and_set(&lock, 1)); 
        
        // --- SEÇÃO CRÍTICA ---
        counter++;
        
        // --- REMAINDER SECTION ---
        lock = 0; // Libera o lock gravando 0
    }
    return NULL;
}

int main() {
    pthread_t t1, t2;
    pthread_create(&t1, NULL, thread_func, NULL);
    pthread_create(&t2, NULL, thread_func, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    
    printf("Contador final (Test-and-Set): %d\n", counter);
    return 0;
}