#include <stdio.h>
#include <pthread.h>

int counter = 0; // Variável compartilhada

void* increment_thread(void* arg) {
    for (int i = 0; i < 1000000; i++) {
        counter++; // Região crítica desprotegida!
    }
    return NULL;
}

int main() {
    pthread_t t1, t2;
    
    // Inicia a execução das Threads [cite: 34]
    pthread_create(&t1, NULL, increment_thread, NULL);
    pthread_create(&t2, NULL, increment_thread, NULL);
    
    // Espera as threads finalizarem [cite: 41]
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    
    // O resultado esperado é 2000000, mas raramente será esse valor devido à condição de corrida.
    printf("Valor final do contador: %d\n", counter);
    return 0;
}