#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdatomic.h>

#define NUM_THREADS 2
#define ITERACOES 1000000

static atomic_int flag[NUM_THREADS];
static atomic_int turn;
static long long contador = 0;

static void entrar_secao_critica(int id)
{
    int outro = 1 - id;
    atomic_store_explicit(&flag[id], 1, memory_order_seq_cst);
    atomic_store_explicit(&turn, outro, memory_order_seq_cst);

    while (atomic_load_explicit(&flag[outro], memory_order_seq_cst) &&
           atomic_load_explicit(&turn, memory_order_seq_cst) == outro)
    {
        ;
    }
}

static void sair_secao_critica(int id)
{
    atomic_store_explicit(&flag[id], 0, memory_order_seq_cst);
}

static void *rotina_thread(void *arg)
{
    int id = *(int *)arg;

    for (int i = 0; i < ITERACOES; i++)
    {
        entrar_secao_critica(id);
        contador++;
        sair_secao_critica(id);
    }

    return NULL;
}

int main(void)
{
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS] = {0, 1};

    atomic_init(&flag[0], 0);
    atomic_init(&flag[1], 0);
    atomic_init(&turn, 0);

    for (int i = 0; i < NUM_THREADS; i++)
    {
        if (pthread_create(&threads[i], NULL, rotina_thread, &ids[i]) != 0)
        {
            perror("pthread_create");
            return EXIT_FAILURE;
        }
    }

    for (int i = 0; i < NUM_THREADS; i++)
    {
        if (pthread_join(threads[i], NULL) != 0)
        {
            perror("pthread_join");
            return EXIT_FAILURE;
        }
    }

    printf("Valor final do contador: %lld\n", contador);
    printf("Valor esperado: %d\n", NUM_THREADS * ITERACOES);

    return EXIT_SUCCESS;
}
