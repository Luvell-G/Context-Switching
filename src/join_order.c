#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sched.h>   

static void* helper(void* arg) {
    (void)arg;
    printf("HELPER\n");
    return NULL;
}

int main(void) {
    pthread_t thread;

    if (pthread_create(&thread, NULL, helper, NULL) != 0) {
        perror("pthread_create");
        return 1;
    }

    pthread_join(thread, NULL);

    printf("MAIN\n");
    return 0;
}