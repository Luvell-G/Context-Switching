#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

static void* helper(void* arg) {
    int* num = (int*)arg;
    *num = 2;
    return NULL;
}

int main(void) {
    int i = 0;
    pthread_t thread;

    if (pthread_create(&thread, NULL, helper, &i) != 0) {
        perror("pthread_create");
        return 1;
    }

    pthread_join(thread, NULL);

    printf("i is %d\n", i);
    return 0;
}