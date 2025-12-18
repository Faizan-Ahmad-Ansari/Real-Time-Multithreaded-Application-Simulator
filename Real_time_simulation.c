#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <stdlib.h>

/* GLOBAL VARIABLES */
sem_t semaphore;
pthread_mutex_t mutex;
int shared_resource = 0;

/* ---------------- THREAD FUNCTION ---------------- */
void* user_thread(void* arg)
{
    int id = *(int*)arg;
    printf("Thread %d: RUNNING (TID=%lu)\n", id, pthread_self());
    sleep(1);
    printf("Thread %d: TERMINATED\n", id);
    return NULL;
}

/* ---------------- MANY TO ONE ---------------- */
void many_to_one()
{
    pthread_t kernel_thread;
    int ids[5];

    printf("\n--- MANY TO ONE THREAD MODEL ---\n");

    for(int i = 0; i < 5; i++)
    {
        ids[i] = i + 1;
        pthread_create(&kernel_thread, NULL, user_thread, &ids[i]);
        pthread_join(kernel_thread, NULL);
    }
}

/* ---------------- ONE TO MANY ---------------- */
void one_to_many()
{
    pthread_t threads[5];
    int ids[5];

    printf("\n--- ONE TO MANY THREAD MODEL ---\n");

    for(int i = 0; i < 5; i++)
    {
        ids[i] = i + 1;
        pthread_create(&threads[i], NULL, user_thread, &ids[i]);
    }

    for(int i = 0; i < 5; i++)
        pthread_join(threads[i], NULL);
}

/* ---------------- MANY TO MANY ---------------- */
void many_to_many()
{
    pthread_t threads[5];
    int ids[5];

    printf("\n--- MANY TO MANY THREAD MODEL ---\n");

    for(int i = 0; i < 5; i++)
    {
        ids[i] = i + 1;
        pthread_create(&threads[i], NULL, user_thread, &ids[i]);
    }

    for(int i = 0; i < 3; i++)
        pthread_join(threads[i], NULL);
}

/* ---------------- SEMAPHORE DEMO ---------------- */
void* semaphore_thread(void* arg)
{
    sem_wait(&semaphore);
    int temp = shared_resource;
    sleep(1);
    shared_resource = temp + 1;
    printf("Semaphore Thread Updated Value: %d\n", shared_resource);
    sem_post(&semaphore);
    return NULL;
}

void semaphore_demo()
{
    pthread_t t1, t2;
    sem_init(&semaphore, 0, 1);
    shared_resource = 0;

    printf("\n--- SEMAPHORE SYNCHRONIZATION ---\n");

    pthread_create(&t1, NULL, semaphore_thread, NULL);
    pthread_create(&t2, NULL, semaphore_thread, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    sem_destroy(&semaphore);
}

/* ---------------- MONITOR DEMO ---------------- */
void* monitor_thread(void* arg)
{
    pthread_mutex_lock(&mutex);
    int temp = shared_resource;
    sleep(1);
    shared_resource = temp + 1;
    printf("Monitor Thread Updated Value: %d\n", shared_resource);
    pthread_mutex_unlock(&mutex);
    return NULL;
}

void monitor_demo()
{
    pthread_t t1, t2;
    pthread_mutex_init(&mutex, NULL);
    shared_resource = 0;

    printf("\n--- MONITOR SYNCHRONIZATION ---\n");

    pthread_create(&t1, NULL, monitor_thread, NULL);
    pthread_create(&t2, NULL, monitor_thread, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    pthread_mutex_destroy(&mutex);
}

/* ---------------- MAIN FUNCTION ---------------- */
int main()
{
    int choice;

    while(1)
    {
        printf("\n======================================\n");
        printf(" REAL-TIME MULTI-THREADED SIMULATOR\n");
        printf("======================================\n");
        printf("1. Many-to-One Thread Model\n");
        printf("2. One-to-Many Thread Model\n");
        printf("3. Many-to-Many Thread Model\n");
        printf("4. Semaphore Synchronization\n");
        printf("5. Monitor Synchronization\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1: many_to_one(); break;
            case 2: one_to_many(); break;
            case 3: many_to_many(); break;
            case 4: semaphore_demo(); break;
            case 5: monitor_demo(); break;
            case 6: exit(0);
            default: printf("Invalid choice!\n");
        }
    }
}
