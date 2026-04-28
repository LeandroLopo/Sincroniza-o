#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

pthread_mutex_t S = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t Q = PTHREAD_MUTEX_INITIALIZER;

void* process_1(void* arg) {
    pthread_mutex_lock(&S); // P1 trava S [cite: 569]
    printf("P1 pegou o recurso S. Tentando pegar Q...\n");
    sleep(1); // Força a troca de contexto
    
    pthread_mutex_lock(&Q); // P1 tenta travar Q (Vai ficar esperando P2) [cite: 571]
    printf("P1 pegou os dois!\n"); // Isso nunca vai imprimir
    
    pthread_mutex_unlock(&Q);
    pthread_mutex_unlock(&S);
    return NULL;
}

void* process_2(void* arg) {
    pthread_mutex_lock(&Q); // P2 trava Q [cite: 573]
    printf("P2 pegou o recurso Q. Tentando pegar S...\n");
    sleep(1); 
    
    pthread_mutex_lock(&S); // P2 tenta travar S (Vai ficar esperando P1) [cite: 575]
    printf("P2 pegou os dois!\n"); // Isso nunca vai imprimir
    
    pthread_mutex_unlock(&S);
    pthread_mutex_unlock(&Q);
    return NULL;
}

int main() {
    pthread_t p1, p2;
    // Execute este código e veja o terminal travar para sempre (Deadlock)
    pthread_create(&p1, NULL, process_1, NULL);
    pthread_create(&p2, NULL, process_2, NULL);
    pthread_join(p1, NULL);
    pthread_join(p2, NULL);
    return 0;
}