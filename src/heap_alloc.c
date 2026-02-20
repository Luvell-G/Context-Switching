#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

static void* helper(void* arg) {
    char* message = (char*)arg;
    strcpy(message, "I am the child");
    return NULL;
}

int main(void) {
    char* message = (char*)malloc(100);
    if (!message) {
        perror("malloc");
        return 1;
    }

    strcpy(message, "I am the parent");

    pthread_t thread;
    if (pthread_create(&thread, NULL, helper, message) != 0) {
        perror("pthread_create");
        free(message);
        return 1;
    }

    pthread_join(thread, NULL);

    printf("%s\n", message);

    free(message);
    return 0;
}