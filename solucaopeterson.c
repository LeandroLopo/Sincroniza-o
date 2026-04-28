#include <stdio.h>
#include <pthread.h>
#include <stdbool.h>

// Variáveis de controle compartilhadas
volatile bool flag[2] = {false, false};
volatile int turn = 0;
int counter = 0;

void* thread_0(void* arg) {
    for (int i = 0; i < 100000; i++) {
        flag[0] = true;         // P0 quer entrar
        turn = 1;               // Dá a vez para P1
        
        // Espera ocupada: "Se P1 quer entrar e é a vez dele, eu espero"
        while (flag[1] && turn == 1); 
        
        // Seção Crítica
        counter++;
        
        flag[0] = false;        // Sai da seção crítica
    }
    return NULL;
}

void* thread_1(void* arg) {
    for (int i = 0; i < 100000; i++) {
        flag[1] = true;         // P1 quer entrar
        turn = 0;               // Dá a vez para P0
        
        while (flag[0] && turn == 0); 
        
        // Seção Crítica
        counter++;
        
        flag[1] = false;        // Sai da seção crítica
    }
    return NULL;
}

int main() {
    pthread_t t0, t1;
    pthread_create(&t0, NULL, thread_0, NULL);
    pthread_create(&t1, NULL, thread_1, NULL);
    pthread_join(t0, NULL);
    pthread_join(t1, NULL);
    
    printf("Contador (Peterson): %d\n", counter);
    return 0;
}