#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

sem_t mutex;   // Protege a variável rdcnt [cite: 768]
sem_t writer;  // Garante acesso exclusivo para o escritor [cite: 769]
int rdcnt = 0; // Conta quantos leitores estão ativos [cite: 770]

void *reader_thread(void *arg)
{
    int id = *((int *)arg);

    sem_wait(&mutex);
    rdcnt++;
    if (rdcnt == 1)
    {
        sem_wait(&writer); // O primeiro leitor trava os escritores [cite: 782]
    }
    sem_post(&mutex);

    printf("Leitor %d lendo a memoria...\n", id);
    sleep(1);

    sem_wait(&mutex);
    rdcnt--;
    if (rdcnt == 0)
    {
        sem_post(&writer); // O último leitor libera os escritores [cite: 787]
    }
    sem_post(&mutex);

    return NULL;
}

void *writer_thread(void *arg)
{
    int id = *((int *)arg);

    sem_wait(&writer); // Escritor precisa de acesso exclusivo [cite: 774]

    printf("Escritor %d modificando a memoria...\n", id);
    sleep(2);

    sem_post(&writer); // Libera o acesso [cite: 775]
    return NULL;
}

int main()
{
    pthread_t r[3], w[2];
    int ids[3] = {1, 2, 3};

    sem_init(&mutex, 0, 1);
    sem_init(&writer, 0, 1);

    pthread_create(&r[0], NULL, reader_thread, &ids[0]);
    pthread_create(&r[1], NULL, reader_thread, &ids[1]);
    pthread_create(&w[0], NULL, writer_thread, &ids[0]);
    pthread_create(&r[2], NULL, reader_thread, &ids[2]);
    pthread_create(&w[1], NULL, writer_thread, &ids[1]);

    for (int i = 0; i < 3; i++)
        pthread_join(r[i], NULL);
    for (int i = 0; i < 2; i++)
        pthread_join(w[i], NULL);

    return 0;
}