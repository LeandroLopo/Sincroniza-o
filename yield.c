#include <stdio.h>
#include <pthread.h>
#include <stdbool.h>
#include <sched.h> // Biblioteca para usar o sched_yield()

volatile bool locked = false;

void lock()
{
    // Tenta adquirir o lock. Se não conseguir, usa yield para liberar a CPU [cite: 320, 321]
    while (__sync_lock_test_and_set(&locked, true))
    {
        sched_yield(); // Pede para o SO escalonar outra thread [cite: 311]
    }
}

void unlock()
{
    __sync_lock_release(&locked);
}

// ... uso normal com lock() e unlock() na seção crítica ...