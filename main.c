#include "bounded_buffer.h"
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_PRODUCERS 4
#define NUM_CONSUMERS 3
#define MSGS_PER_PRODUCER 10
#define BUFFER_SIZE 8

struct bounded_buffer queue;

void *producer(void *ptr);
void *consumer(void *ptr);

int main() {
    bounded_buffer_init(&queue, BUFFER_SIZE);

    pthread_t prod_threads[NUM_PRODUCERS];
    pthread_t cons_threads[NUM_CONSUMERS];

    int prod_ids[NUM_PRODUCERS];
    for (int i = 0; i < NUM_PRODUCERS; i++) {
        prod_ids[i] = i;
        pthread_create(&prod_threads[i], NULL, producer, &prod_ids[i]);
    }
    for (int i = 0; i < NUM_CONSUMERS; i++) {
        pthread_create(&cons_threads[i], NULL, consumer, NULL);
    }

    /* Wait for all producers to finish, then sleep to let consumers drain */
    for (int i = 0; i < NUM_PRODUCERS; i++)
        pthread_join(prod_threads[i], NULL);

    sleep(5);
    exit(0);
}

void *producer(void *ptr) {
    int id = *(int *)ptr;
    for (int i = 0; i < MSGS_PER_PRODUCER; i++) {
        char *msg = malloc(64);
        snprintf(msg, 64, "producer %d: message %d", id, i);
        printf("Produced: %s\n", msg);
        bounded_buffer_push(&queue, msg);
    }
    return NULL;
}

void *consumer(void *ptr) {
    (void)ptr;
    while (1) {
        char *msg = (char *)bounded_buffer_pop(&queue);
        printf("Consumed: %s\n", msg);
        free(msg);
    }
    return NULL;
}
